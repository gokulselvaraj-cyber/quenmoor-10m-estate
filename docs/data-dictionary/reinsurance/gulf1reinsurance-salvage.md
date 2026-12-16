# Gulf1Reinsurance Salvage

Underwriting authority limits apply to the gulf1reinsurance salvage; amounts above the limit go to a referral queue.
Finance reconciles the gulf1reinsurance salvage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| reinsurance ref | str | 12 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| updated ts | ts | 26 |

Owner: Operations team.
