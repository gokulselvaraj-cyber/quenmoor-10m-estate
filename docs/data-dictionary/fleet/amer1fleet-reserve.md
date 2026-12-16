# Amer1Fleet Reserve

Finance reconciles the amer1fleet reserve totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer1fleet reserve; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| fleet ref | str | 10 |
| container count | int | 5 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| country code | code | 2 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |

Owner: Claims team.
