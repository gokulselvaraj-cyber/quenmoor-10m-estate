# Baltic Transit Invoice

Finance reconciles the baltic transit invoice totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic transit invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| transit ref | str | 16 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| expiry date | date | 8 |
| contact email | str | 80 |
| container count | int | 5 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| rate pct | dec | 7 |

Owner: Operations team.
