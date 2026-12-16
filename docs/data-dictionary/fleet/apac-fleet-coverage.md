# Apac Fleet Coverage

Finance reconciles the apac fleet coverage totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac fleet coverage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| fleet ref | str | 12 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| status code | code | 3 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| quantity | int | 9 |
| port of loading | str | 5 |

Owner: Underwriting team.
