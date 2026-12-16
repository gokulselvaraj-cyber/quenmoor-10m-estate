# Amer1Inland Retrocession

The nightly batch picks up open amer1inland retrocession records and carries them into the bordereau extract.
The amer1inland retrocession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| inland ref | str | 10 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| quantity | int | 9 |
| priority | int | 3 |
| port of loading | str | 5 |
| line count | int | 5 |
| country code | code | 2 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Underwriting team.
