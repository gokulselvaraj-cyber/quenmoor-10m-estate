# Baltic1Marine Excess

The nightly batch picks up open baltic1marine excess records and carries them into the bordereau extract.
Finance reconciles the baltic1marine excess totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| marine ref | str | 12 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| line count | int | 5 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| contact email | str | 80 |

Owner: Reinsurance team.
