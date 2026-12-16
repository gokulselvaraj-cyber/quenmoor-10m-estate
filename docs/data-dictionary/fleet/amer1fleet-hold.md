# Amer1Fleet Hold

The nightly batch picks up open amer1fleet hold records and carries them into the bordereau extract.
Every change to a amer1fleet hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| fleet ref | str | 10 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| expiry date | date | 8 |
| created by | str | 12 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| priority | int | 3 |
| insured name | str | 60 |

Owner: Finance team.
