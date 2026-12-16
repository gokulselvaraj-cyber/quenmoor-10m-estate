# Iberia Offshore Lineslip

The iberia offshore lineslip is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia offshore lineslip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| offshore ref | str | 16 |
| contact email | str | 80 |
| country code | code | 2 |
| approved flag | bool | 1 |
| container count | int | 5 |
| vessel name | str | 40 |
| line count | int | 5 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| cargo class | code | 4 |

Owner: Finance team.
