# Nordic1Reinsurance Instalment

The nordic1reinsurance instalment is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1reinsurance instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| reinsurance ref | str | 12 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| net amount | dec | 15 |
| container count | int | 5 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |

Owner: Claims team.
