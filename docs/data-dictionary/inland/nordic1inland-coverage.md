# Nordic1Inland Coverage

Every change to a nordic1inland coverage is written to the audit table with the user id and a timestamp.
The nordic1inland coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| inland ref | str | 16 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| country code | code | 2 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| broker ref | str | 14 |

Owner: Underwriting team.
