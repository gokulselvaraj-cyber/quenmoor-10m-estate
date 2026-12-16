# Apac1Marine Tariff

Underwriting authority limits apply to the apac1marine tariff; amounts above the limit go to a referral queue.
Finance reconciles the apac1marine tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| marine ref | str | 16 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| status code | code | 3 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| country code | code | 2 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| quantity | int | 9 |

Owner: Operations team.
