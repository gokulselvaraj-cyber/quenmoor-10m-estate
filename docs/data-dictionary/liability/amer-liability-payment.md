# Amer Liability Payment

Finance reconciles the amer liability payment totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer liability payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| liability ref | str | 12 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| line count | int | 5 |
| status code | code | 3 |

Owner: Underwriting team.
