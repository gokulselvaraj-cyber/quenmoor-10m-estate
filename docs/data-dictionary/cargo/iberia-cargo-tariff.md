# Iberia Cargo Tariff

Every change to a iberia cargo tariff is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia cargo tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| cargo ref | str | 12 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| priority | int | 3 |
| status code | code | 3 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| insured name | str | 60 |
| quantity | int | 9 |
| country code | code | 2 |
| created by | str | 12 |
| tax amount | dec | 13 |

Owner: Operations team.
