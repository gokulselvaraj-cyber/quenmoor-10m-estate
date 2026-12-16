# Levant2Transit Reconciliation

The nightly batch picks up open levant2transit reconciliation records and carries them into the bordereau extract.
The levant2transit reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| transit ref | str | 12 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| priority | int | 3 |

Owner: Finance team.
