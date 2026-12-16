# Gulf Offshore Salvage

Underwriting authority limits apply to the gulf offshore salvage; amounts above the limit go to a referral queue.
Finance reconciles the gulf offshore salvage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| offshore ref | str | 10 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| container count | int | 5 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| country code | code | 2 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
