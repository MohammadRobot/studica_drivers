# Offline ROS package schemas

Unmodified from ros-infrastructure/rep commit
`11ca24a41f31480dfb9562ba99f2a5b93d3ebda5`, directory `xsd`:

- [package_format3.xsd](https://github.com/ros-infrastructure/rep/blob/11ca24a41f31480dfb9562ba99f2a5b93d3ebda5/xsd/package_format3.xsd)
  SHA256 `f096a197ed6d7878984bb2501a55f7f1bd4895d254399fb7857e154bfb644f41`
- [package_common.xsd](https://github.com/ros-infrastructure/rep/blob/11ca24a41f31480dfb9562ba99f2a5b93d3ebda5/xsd/package_common.xsd)
  SHA256 `941ea8645344f3c4b7b9d7e68799898309d65a18225fa9cbef4169d95d1a3211`

The build generates an XML catalog mapping the package's schema URL to these
files. XML validation remains enabled in network-isolated tests.
