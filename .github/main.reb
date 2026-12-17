Rebol [
	purpose: "Specification for the Rebol-Zlib-ng CI workflow"
]

name: "Rebol-Zlib-ng CI"
nest: %Rebol-Zlib-ng.nest
on: [
	push pull_request [branches: [main]]
]
jobs: [
	windows [runs-on: windows-2022 arch: [x64 x86 arm64]]
	linux   [arch: [x64 x86]]
	macos   [arch: [x64 arm64] if-rule: manual]
]
steps: [
	install "32bit gcc" [gcc-multilib g++-multilib] only linux
	cache  @zlib-ng
	lib    "Static Zlib-ng library @ARCH@" %cmake-zlib-ng-@ARCH@
	build  "Rebol/Zlib-ng extension @ARCH@" %zlib-ng-@ARCH@.rebx %zlib-ng-@OS@-@ARCH@.rebx
	test        %ci-test.r3            skip [windows-arm64 linux-x86]

	lib    "Shared Zlib-ng library @ARCH@" %cmake-zlib-ng-shared-@ARCH@
	build  "Rebol/Zlib-ng shared extension @ARCH@" %zlib-ng-shared-@ARCH@.rebx %zlib-ng-shared-@OS@-@ARCH@.rebx
	test/shared %ci-test.r3 "--shared" skip [windows-arm64 linux-x86]

	upload %*.rebx* skip windows
	upload/as "unsigned" %*.rebx only windows id @upload-unsigned
	uses "Sign with SignPath" "signpath/github-action-submit-signing-request@v2" [
		api-token:                   "${{ secrets.SIGNPATH_API_TOKEN }}"
		organization-id:             "${{ vars.SIGNPATH_ORGANIZATION_ID }}"
		project-slug:                "${{ vars.SIGNPATH_PROJECT_SLUG }}"
		signing-policy-slug:         "test-signing"
		artifact-configuration-slug: "windows-rebx"
		github-artifact-id:          "${{ steps.upload-unsigned.outputs.artifact-id }}"
		wait-for-completion:         true
		output-artifact-directory:   "./signed"
	] only windows if "github.event_name != 'pull_request'"
	upload/as "signed" %./signed/*.rebx only windows if "github.event_name != 'pull_request'"
]
