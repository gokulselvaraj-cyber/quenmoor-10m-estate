# Amer1Project Tariff

Every change to a amer1project tariff is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1project tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| project ref | str | 16 |
| vessel name | str | 40 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| country code | code | 2 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| created by | str | 12 |

Owner: Finance team.
