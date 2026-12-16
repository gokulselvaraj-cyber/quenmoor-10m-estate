# Iberia Marine Renewal

Finance reconciles the iberia marine renewal totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia marine renewal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| marine ref | str | 10 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
