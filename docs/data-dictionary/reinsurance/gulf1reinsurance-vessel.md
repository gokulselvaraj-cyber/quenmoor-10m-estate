# Gulf1Reinsurance Vessel

The gulf1reinsurance vessel is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf1reinsurance vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| reinsurance ref | str | 10 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| country code | code | 2 |
| treaty ref | str | 12 |

Owner: Finance team.
