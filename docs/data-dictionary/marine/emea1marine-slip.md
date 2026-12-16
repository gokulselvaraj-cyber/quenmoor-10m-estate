# Emea1Marine Slip

Underwriting authority limits apply to the emea1marine slip; amounts above the limit go to a referral queue.
Finance reconciles the emea1marine slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| marine ref | str | 10 |
| vessel name | str | 40 |
| status code | code | 3 |
| contact email | str | 80 |
| line count | int | 5 |
| created by | str | 12 |
| container count | int | 5 |
| quantity | int | 9 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |

Owner: Finance team.
