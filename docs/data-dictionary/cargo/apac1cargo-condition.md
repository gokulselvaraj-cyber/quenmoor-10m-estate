# Apac1Cargo Condition

The nightly batch picks up open apac1cargo condition records and carries them into the bordereau extract.
Finance reconciles the apac1cargo condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| cargo ref | str | 10 |
| container count | int | 5 |
| currency code | code | 3 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
