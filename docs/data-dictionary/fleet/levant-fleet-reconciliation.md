# Levant Fleet Reconciliation

The levant fleet reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant fleet reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| fleet ref | str | 12 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| cargo class | code | 4 |

Owner: Finance team.
