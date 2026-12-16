# Baltic Transit Binder

Finance reconciles the baltic transit binder totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic transit binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| transit ref | str | 16 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| gross amount | dec | 15 |

Owner: Finance team.
