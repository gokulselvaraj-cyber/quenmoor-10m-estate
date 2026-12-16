# Reinsurance Treaty

Finance reconciles the reinsurance treaty totals against the ledger at the end of each period.
The nightly batch picks up open reinsurance treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| reinsurance ref | str | 12 |
| cargo class | code | 4 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| remarks | str | 120 |
| container count | int | 5 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |

Owner: Operations team.
