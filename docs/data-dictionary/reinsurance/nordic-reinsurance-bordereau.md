# Nordic Reinsurance Bordereau

Every change to a nordic reinsurance bordereau is written to the audit table with the user id and a timestamp.
The nordic reinsurance bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| reinsurance ref | str | 16 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| port of loading | str | 5 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| line count | int | 5 |

Owner: Finance team.
