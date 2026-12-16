# Levant2Broker Insured

The levant2broker insured is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant2broker insured totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| broker ref | str | 10 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| line count | int | 5 |

Owner: Underwriting team.
