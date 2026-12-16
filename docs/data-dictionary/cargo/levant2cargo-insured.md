# Levant2Cargo Insured

The levant2cargo insured is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant2cargo insured totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| cargo ref | str | 12 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| country code | code | 2 |
| remarks | str | 120 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| vessel name | str | 40 |

Owner: Reinsurance team.
