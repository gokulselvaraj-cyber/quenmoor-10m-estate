# Iberia Storage Retrocession

Underwriting authority limits apply to the iberia storage retrocession; amounts above the limit go to a referral queue.
Finance reconciles the iberia storage retrocession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| storage ref | str | 10 |
| priority | int | 3 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| line count | int | 5 |
| created ts | ts | 26 |
| insured name | str | 60 |
| expiry date | date | 8 |
| vessel name | str | 40 |

Owner: Underwriting team.
