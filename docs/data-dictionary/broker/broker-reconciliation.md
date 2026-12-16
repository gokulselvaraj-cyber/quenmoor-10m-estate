# Broker Reconciliation

The nightly batch picks up open broker reconciliation records and carries them into the bordereau extract.
The broker reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| broker ref | str | 10 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |

Owner: Claims team.
