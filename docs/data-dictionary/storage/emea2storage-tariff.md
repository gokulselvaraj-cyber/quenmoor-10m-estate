# Emea2Storage Tariff

Underwriting authority limits apply to the emea2storage tariff; amounts above the limit go to a referral queue.
Every change to a emea2storage tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| storage ref | str | 16 |
| peril code | code | 4 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| status code | code | 3 |
| settlement date | date | 8 |
| remarks | str | 120 |

Owner: Finance team.
