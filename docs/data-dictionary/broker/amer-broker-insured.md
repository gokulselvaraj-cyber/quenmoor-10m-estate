# Amer Broker Insured

Every change to a amer broker insured is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer broker insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| broker ref | str | 10 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| remarks | str | 120 |
| gross amount | dec | 15 |

Owner: Finance team.
