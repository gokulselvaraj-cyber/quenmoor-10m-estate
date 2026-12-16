# Iberia1Storage Retrocession

Finance reconciles the iberia1storage retrocession totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia1storage retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| storage ref | str | 10 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| contact email | str | 80 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| line count | int | 5 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |

Owner: Underwriting team.
