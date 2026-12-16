# Gulf1Liability Treaty

Underwriting authority limits apply to the gulf1liability treaty; amounts above the limit go to a referral queue.
Finance reconciles the gulf1liability treaty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| liability ref | str | 10 |
| gross amount | dec | 15 |
| status code | code | 3 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| peril code | code | 4 |
| currency code | code | 3 |

Owner: Claims team.
