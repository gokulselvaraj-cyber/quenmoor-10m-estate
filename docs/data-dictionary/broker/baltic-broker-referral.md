# Baltic Broker Referral

Finance reconciles the baltic broker referral totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic broker referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| broker ref | str | 16 |
| status code | code | 3 |
| created ts | ts | 26 |
| container count | int | 5 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| created by | str | 12 |

Owner: Operations team.
