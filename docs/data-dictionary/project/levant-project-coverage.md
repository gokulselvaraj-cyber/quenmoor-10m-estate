# Levant Project Coverage

The nightly batch picks up open levant project coverage records and carries them into the bordereau extract.
The levant project coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| project ref | str | 10 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
