# Iberia Hull Rate

The iberia hull rate is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia hull rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| hull ref | str | 10 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| net amount | dec | 15 |
| priority | int | 3 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Finance team.
