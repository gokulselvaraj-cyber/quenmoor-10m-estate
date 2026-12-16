# Amer Liability Tariff

Every change to a amer liability tariff is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer liability tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| liability ref | str | 12 |
| created ts | ts | 26 |
| status code | code | 3 |
| currency code | code | 3 |
| created by | str | 12 |
| priority | int | 3 |
| broker ref | str | 14 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |

Owner: Finance team.
