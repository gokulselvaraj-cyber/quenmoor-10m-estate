# Amer Hull Ledger

The amer hull ledger is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer hull ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| hull ref | str | 12 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| updated ts | ts | 26 |

Owner: Finance team.
