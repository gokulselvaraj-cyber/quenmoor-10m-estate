# Iberia Liability Warranty

Finance reconciles the iberia liability warranty totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia liability warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| liability ref | str | 12 |
| settlement date | date | 8 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| container count | int | 5 |
| status code | code | 3 |
| gross amount | dec | 15 |
| country code | code | 2 |

Owner: Claims team.
