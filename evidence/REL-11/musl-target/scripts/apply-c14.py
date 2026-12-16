import json, pathlib, sys
root = pathlib.Path(sys.argv[1])
def rep(path, old, new, count=1):
    p = root / path
    s = p.read_text()
    assert s.count(old) == count, (path, old, s.count(old))
    p.write_text(s.replace(old, new))
rep("package.json", '"version": "0.1.0",', '"version": "1.0.0",')
section = pathlib.Path("/tmp/rel11/musl/changelog-1.0.0.md").read_text()
rep("CHANGELOG.md", "\n## 0.1.0\n", "\n" + section + "\n## 0.1.0\n")
rep("README.md", "**Status:** version 0.1.0 ([CHANGELOG.md](CHANGELOG.md))", "**Status:** version 1.0.0 ([CHANGELOG.md](CHANGELOG.md))")
rep("README.md", "releases/download/v0.1.0/c23-compat-0.1.0.tgz", "releases/download/v1.0.0/c23-compat-1.0.0.tgz")
rep("README.md", "base=https://github.com/S-L-A-K-E-R/C23_compat/releases/download/v0.1.0", "base=https://github.com/S-L-A-K-E-R/C23_compat/releases/download/v1.0.0")
rep("README.md", 'curl -L -O "$base/c23-compat-0.1.0.tgz" -O "$base/c23-compat-0.1.0.manifest.json" -O "$base/SHA256SUMS"', 'curl -L -O "$base/c23-compat-1.0.0.tgz" -O "$base/c23-compat-1.0.0.manifest.json" -O "$base/SHA256SUMS"')
rep("README.md", "tar -xzf c23-compat-0.1.0.tgz --strip-components=2 package/dist", "tar -xzf c23-compat-1.0.0.tgz --strip-components=2 package/dist")
rep("README.md", "Before 1.0.0, the minor version plays the major version's role. 1.0.0 comes once the native musl target and the planted-fault suite run in CI.",
    "Version 1.0.0 came once the checks ran with the native musl target and planted every recorded fault in CI; before it, the minor version played the major version's role.")
