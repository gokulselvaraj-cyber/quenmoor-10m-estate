# Iberia Liability Accumulation

Underwriting authority limits apply to the iberia liability accumulation; amounts above the limit go to a referral queue.
Finance reconciles the iberia liability accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| liability ref | str | 12 |
| container count | int | 5 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| status code | code | 3 |
| broker ref | str | 14 |
| country code | code | 2 |

Owner: Underwriting team.
