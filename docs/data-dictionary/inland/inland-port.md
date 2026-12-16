# Inland Port

Underwriting authority limits apply to the inland port; amounts above the limit go to a referral queue.
Finance reconciles the inland port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| inland ref | str | 12 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| container count | int | 5 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| created by | str | 12 |
| status code | code | 3 |
| expiry date | date | 8 |
| priority | int | 3 |
| settlement date | date | 8 |
| tax amount | dec | 13 |

Owner: Underwriting team.
