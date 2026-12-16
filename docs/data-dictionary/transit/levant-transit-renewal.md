# Levant Transit Renewal

Underwriting authority limits apply to the levant transit renewal; amounts above the limit go to a referral queue.
Finance reconciles the levant transit renewal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| transit ref | str | 16 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| currency code | code | 3 |
| effective date | date | 8 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |

Owner: Finance team.
