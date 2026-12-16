# Iberia1Project Rate

Every change to a iberia1project rate is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia1project rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| project ref | str | 10 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| country code | code | 2 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| container count | int | 5 |
| vessel name | str | 40 |

Owner: Finance team.
