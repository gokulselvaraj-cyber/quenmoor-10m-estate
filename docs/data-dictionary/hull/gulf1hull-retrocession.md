# Gulf1Hull Retrocession

Finance reconciles the gulf1hull retrocession totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf1hull retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| hull ref | str | 12 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| container count | int | 5 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| contact email | str | 80 |

Owner: Underwriting team.
