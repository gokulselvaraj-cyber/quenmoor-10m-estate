# Levant Transit Settlement

Finance reconciles the levant transit settlement totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant transit settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| transit ref | str | 10 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| status code | code | 3 |
| port of discharge | str | 5 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |

Owner: Finance team.
