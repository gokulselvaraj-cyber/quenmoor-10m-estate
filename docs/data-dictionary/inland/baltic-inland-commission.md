# Baltic Inland Commission

Underwriting authority limits apply to the baltic inland commission; amounts above the limit go to a referral queue.
Finance reconciles the baltic inland commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| inland ref | str | 16 |
| contact email | str | 80 |
| settlement date | date | 8 |
| currency code | code | 3 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| gross amount | dec | 15 |

Owner: Finance team.
