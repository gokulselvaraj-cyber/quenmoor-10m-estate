# Iberia Transit Salvage

The nightly batch picks up open iberia transit salvage records and carries them into the bordereau extract.
Every change to a iberia transit salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| transit ref | str | 16 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| container count | int | 5 |
| remarks | str | 120 |
| expiry date | date | 8 |
| status code | code | 3 |
| net amount | dec | 15 |
| priority | int | 3 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| broker ref | str | 14 |

Owner: Finance team.
