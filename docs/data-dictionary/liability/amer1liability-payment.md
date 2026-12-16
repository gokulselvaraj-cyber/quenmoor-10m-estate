# Amer1Liability Payment

The nightly batch picks up open amer1liability payment records and carries them into the bordereau extract.
The amer1liability payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| liability ref | str | 10 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| created by | str | 12 |
| port of loading | str | 5 |

Owner: Claims team.
