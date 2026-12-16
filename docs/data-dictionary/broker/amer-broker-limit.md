# Amer Broker Limit

The nightly batch picks up open amer broker limit records and carries them into the bordereau extract.
The nightly batch picks up open amer broker limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| broker ref | str | 16 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| vessel name | str | 40 |
| quantity | int | 9 |
| country code | code | 2 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
