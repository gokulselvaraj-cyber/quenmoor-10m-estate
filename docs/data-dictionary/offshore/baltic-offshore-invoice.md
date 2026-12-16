# Baltic Offshore Invoice

Underwriting authority limits apply to the baltic offshore invoice; amounts above the limit go to a referral queue.
Finance reconciles the baltic offshore invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| offshore ref | str | 10 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| line count | int | 5 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| container count | int | 5 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Finance team.
