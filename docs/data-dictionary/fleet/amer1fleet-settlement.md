# Amer1Fleet Settlement

Every change to a amer1fleet settlement is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer1fleet settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| fleet ref | str | 10 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| line count | int | 5 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |

Owner: Finance team.
