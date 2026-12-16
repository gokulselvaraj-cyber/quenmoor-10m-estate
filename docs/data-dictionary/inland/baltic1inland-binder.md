# Baltic1Inland Binder

Underwriting authority limits apply to the baltic1inland binder; amounts above the limit go to a referral queue.
Finance reconciles the baltic1inland binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| inland ref | str | 12 |
| contact email | str | 80 |
| line count | int | 5 |
| remarks | str | 120 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| net amount | dec | 15 |
| container count | int | 5 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |

Owner: Finance team.
