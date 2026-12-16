# Nordic1Inland Binder

The nightly batch picks up open nordic1inland binder records and carries them into the bordereau extract.
Finance reconciles the nordic1inland binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| inland ref | str | 16 |
| tax amount | dec | 13 |
| container count | int | 5 |
| contact email | str | 80 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |

Owner: Finance team.
