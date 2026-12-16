# Levant2Transit Invoice

The nightly batch picks up open levant2transit invoice records and carries them into the bordereau extract.
The levant2transit invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| transit ref | str | 16 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| line count | int | 5 |
| created by | str | 12 |
| lien flag | bool | 1 |
| country code | code | 2 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| status code | code | 3 |
| quantity | int | 9 |

Owner: Reinsurance team.
