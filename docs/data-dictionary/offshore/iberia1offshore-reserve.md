# Iberia1Offshore Reserve

Underwriting authority limits apply to the iberia1offshore reserve; amounts above the limit go to a referral queue.
Finance reconciles the iberia1offshore reserve totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| offshore ref | str | 16 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| remarks | str | 120 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| quantity | int | 9 |
| port of loading | str | 5 |

Owner: Operations team.
