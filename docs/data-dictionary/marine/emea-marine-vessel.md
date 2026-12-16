# Emea Marine Vessel

The emea marine vessel is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea marine vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| marine ref | str | 16 |
| container count | int | 5 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| created by | str | 12 |
| approved flag | bool | 1 |

Owner: Finance team.
