# Nordic Reinsurance Clause

Every change to a nordic reinsurance clause is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic reinsurance clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| reinsurance ref | str | 12 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| created ts | ts | 26 |

Owner: Finance team.
