# Levant2Cargo Endorsement

The nightly batch picks up open levant2cargo endorsement records and carries them into the bordereau extract.
The levant2cargo endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| cargo ref | str | 10 |
| quantity | int | 9 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| container count | int | 5 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| created by | str | 12 |
| currency code | code | 3 |
| peril code | code | 4 |
| remarks | str | 120 |
| updated ts | ts | 26 |

Owner: Underwriting team.
