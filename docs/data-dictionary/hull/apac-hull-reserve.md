# Apac Hull Reserve

The nightly batch picks up open apac hull reserve records and carries them into the bordereau extract.
The apac hull reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| hull ref | str | 12 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |

Owner: Operations team.
