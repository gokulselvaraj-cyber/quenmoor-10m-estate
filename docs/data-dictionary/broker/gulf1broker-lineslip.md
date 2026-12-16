# Gulf1Broker Lineslip

Finance reconciles the gulf1broker lineslip totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf1broker lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| broker ref | str | 16 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| remarks | str | 120 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
