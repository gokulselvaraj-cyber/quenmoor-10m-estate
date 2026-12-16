# Iberia1Fleet Invoice

Finance reconciles the iberia1fleet invoice totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia1fleet invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| fleet ref | str | 10 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| created by | str | 12 |
| effective date | date | 8 |

Owner: Operations team.
