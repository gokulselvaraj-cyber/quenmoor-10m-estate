# Amer Broker Payment

The nightly batch picks up open amer broker payment records and carries them into the bordereau extract.
The nightly batch picks up open amer broker payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| broker ref | str | 16 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| status code | code | 3 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| quantity | int | 9 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |

Owner: Operations team.
