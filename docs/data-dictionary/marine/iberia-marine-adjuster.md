# Iberia Marine Adjuster

Finance reconciles the iberia marine adjuster totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia marine adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| marine ref | str | 16 |
| lien flag | bool | 1 |
| line count | int | 5 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |

Owner: Claims team.
