# Gulf1Transit Endorsement

Finance reconciles the gulf1transit endorsement totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf1transit endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| transit ref | str | 10 |
| status code | code | 3 |
| created ts | ts | 26 |
| container count | int | 5 |
| effective date | date | 8 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
