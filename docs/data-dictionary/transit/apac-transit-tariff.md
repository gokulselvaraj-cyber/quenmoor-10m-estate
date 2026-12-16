# Apac Transit Tariff

Underwriting authority limits apply to the apac transit tariff; amounts above the limit go to a referral queue.
Every change to a apac transit tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| transit ref | str | 10 |
| created by | str | 12 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| vessel name | str | 40 |
| lien flag | bool | 1 |

Owner: Finance team.
