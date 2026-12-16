# Amer1Offshore Audit

The nightly batch picks up open amer1offshore audit records and carries them into the bordereau extract.
The amer1offshore audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| offshore ref | str | 16 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| created ts | ts | 26 |
| port of discharge | str | 5 |

Owner: Underwriting team.
