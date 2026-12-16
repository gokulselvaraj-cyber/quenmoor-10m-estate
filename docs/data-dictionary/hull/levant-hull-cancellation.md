# Levant Hull Cancellation

The nightly batch picks up open levant hull cancellation records and carries them into the bordereau extract.
The nightly batch picks up open levant hull cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| hull ref | str | 16 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| remarks | str | 120 |
| effective date | date | 8 |
| broker ref | str | 14 |
| created by | str | 12 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Finance team.
