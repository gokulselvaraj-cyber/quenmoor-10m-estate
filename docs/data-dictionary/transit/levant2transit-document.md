# Levant2Transit Document

The levant2transit document is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant2transit document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| transit ref | str | 16 |
| vessel name | str | 40 |
| created by | str | 12 |
| gross amount | dec | 15 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| contact email | str | 80 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
