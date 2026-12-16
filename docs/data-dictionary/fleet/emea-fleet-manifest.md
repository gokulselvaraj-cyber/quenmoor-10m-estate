# Emea Fleet Manifest

The nightly batch picks up open emea fleet manifest records and carries them into the bordereau extract.
The nightly batch picks up open emea fleet manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| fleet ref | str | 12 |
| priority | int | 3 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| currency code | code | 3 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |

Owner: Finance team.
