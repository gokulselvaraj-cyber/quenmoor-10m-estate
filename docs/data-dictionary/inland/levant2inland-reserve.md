# Levant2Inland Reserve

Finance reconciles the levant2inland reserve totals against the ledger at the end of each period.
The nightly batch picks up open levant2inland reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| inland ref | str | 16 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| container count | int | 5 |

Owner: Underwriting team.
