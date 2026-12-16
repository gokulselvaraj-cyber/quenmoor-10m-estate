# Gulf Liability Allocation

Finance reconciles the gulf liability allocation totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf liability allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| liability ref | str | 10 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| created by | str | 12 |

Owner: Operations team.
