# Nordic Storage Renewal

The nordic storage renewal is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic storage renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| storage ref | str | 10 |
| container count | int | 5 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| insured name | str | 60 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |

Owner: Finance team.
