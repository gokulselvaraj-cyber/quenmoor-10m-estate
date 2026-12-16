# Apac Fleet Surveyor

The apac fleet surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac fleet surveyor totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| fleet ref | str | 12 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| priority | int | 3 |
| insured name | str | 60 |
| status code | code | 3 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| remarks | str | 120 |

Owner: Underwriting team.
