# Amer1Marine Policy

Every change to a amer1marine policy is written to the audit table with the user id and a timestamp.
The amer1marine policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| marine ref | str | 12 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |

Owner: Finance team.
