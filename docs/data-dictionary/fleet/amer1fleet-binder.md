# Amer1Fleet Binder

The amer1fleet binder is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer1fleet binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| fleet ref | str | 12 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |

Owner: Finance team.
