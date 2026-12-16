# Iberia Liability Coverage

The nightly batch picks up open iberia liability coverage records and carries them into the bordereau extract.
Every change to a iberia liability coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| liability ref | str | 16 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| quantity | int | 9 |
| country code | code | 2 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |

Owner: Finance team.
