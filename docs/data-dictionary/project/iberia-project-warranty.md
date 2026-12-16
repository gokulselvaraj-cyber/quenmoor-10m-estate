# Iberia Project Warranty

Finance reconciles the iberia project warranty totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia project warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| project ref | str | 12 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| created by | str | 12 |
| approved flag | bool | 1 |
| line count | int | 5 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |

Owner: Operations team.
