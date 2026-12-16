# Cargo Statement

The nightly batch picks up open cargo statement records and carries them into the bordereau extract.
The cargo statement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| cargo ref | str | 16 |
| lien flag | bool | 1 |
| country code | code | 2 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| quantity | int | 9 |
| contact email | str | 80 |
| currency code | code | 3 |

Owner: Claims team.
