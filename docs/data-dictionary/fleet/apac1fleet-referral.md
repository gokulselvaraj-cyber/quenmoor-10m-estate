# Apac1Fleet Referral

The apac1fleet referral is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac1fleet referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| fleet ref | str | 10 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| container count | int | 5 |
| created by | str | 12 |

Owner: Underwriting team.
