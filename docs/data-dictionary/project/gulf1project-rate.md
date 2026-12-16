# Gulf1Project Rate

Finance reconciles the gulf1project rate totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf1project rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| project ref | str | 16 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| created by | str | 12 |

Owner: Finance team.
