# Gulf1Reinsurance Invoice

Every change to a gulf1reinsurance invoice is written to the audit table with the user id and a timestamp.
The gulf1reinsurance invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| reinsurance ref | str | 16 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| created ts | ts | 26 |

Owner: Claims team.
