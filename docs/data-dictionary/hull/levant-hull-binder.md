# Levant Hull Binder

The nightly batch picks up open levant hull binder records and carries them into the bordereau extract.
Finance reconciles the levant hull binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| hull ref | str | 10 |
| priority | int | 3 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| created by | str | 12 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| cargo class | code | 4 |

Owner: Operations team.
