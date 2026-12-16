# Amer1Marine Treaty

The nightly batch picks up open amer1marine treaty records and carries them into the bordereau extract.
Every change to a amer1marine treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| marine ref | str | 10 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| contact email | str | 80 |

Owner: Finance team.
