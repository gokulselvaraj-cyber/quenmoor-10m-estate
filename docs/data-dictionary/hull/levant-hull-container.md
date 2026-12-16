# Levant Hull Container

Finance reconciles the levant hull container totals against the ledger at the end of each period.
The nightly batch picks up open levant hull container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| hull ref | str | 10 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| created by | str | 12 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |

Owner: Claims team.
