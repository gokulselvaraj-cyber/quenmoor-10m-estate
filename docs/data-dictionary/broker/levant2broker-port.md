# Levant2Broker Port

Underwriting authority limits apply to the levant2broker port; amounts above the limit go to a referral queue.
Finance reconciles the levant2broker port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| broker ref | str | 10 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| status code | code | 3 |
| priority | int | 3 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| peril code | code | 4 |
| updated ts | ts | 26 |

Owner: Finance team.
