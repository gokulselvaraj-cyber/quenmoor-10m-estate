# Emea Transit Tariff

Underwriting authority limits apply to the emea transit tariff; amounts above the limit go to a referral queue.
Every change to a emea transit tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| transit ref | str | 10 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| broker ref | str | 14 |
| created by | str | 12 |
| line count | int | 5 |

Owner: Finance team.
