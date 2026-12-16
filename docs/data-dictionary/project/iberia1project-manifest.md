# Iberia1Project Manifest

The iberia1project manifest is created when the broker binds cover and is closed once the final settlement is posted.
The iberia1project manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| project ref | str | 10 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| country code | code | 2 |

Owner: Claims team.
