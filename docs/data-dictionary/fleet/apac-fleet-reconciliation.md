# Apac Fleet Reconciliation

The apac fleet reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
The apac fleet reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| fleet ref | str | 10 |
| created by | str | 12 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| country code | code | 2 |

Owner: Finance team.
