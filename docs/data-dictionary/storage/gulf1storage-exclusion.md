# Gulf1Storage Exclusion

Finance reconciles the gulf1storage exclusion totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf1storage exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| storage ref | str | 12 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| created by | str | 12 |
| line count | int | 5 |
| broker ref | str | 14 |

Owner: Operations team.
