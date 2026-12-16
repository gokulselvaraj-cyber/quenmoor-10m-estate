# Nordic1Reinsurance Depot

Every change to a nordic1reinsurance depot is written to the audit table with the user id and a timestamp.
The nordic1reinsurance depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| reinsurance ref | str | 12 |
| insured name | str | 60 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| priority | int | 3 |
| status code | code | 3 |
| contact email | str | 80 |
| container count | int | 5 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
