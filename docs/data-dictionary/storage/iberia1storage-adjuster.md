# Iberia1Storage Adjuster

Finance reconciles the iberia1storage adjuster totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia1storage adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| storage ref | str | 12 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| line count | int | 5 |
| effective date | date | 8 |

Owner: Finance team.
