# Amer1Reinsurance Bordereau

The amer1reinsurance bordereau is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer1reinsurance bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| reinsurance ref | str | 12 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| status code | code | 3 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Finance team.
