# Iberia1Fleet Peril

Every change to a iberia1fleet peril is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia1fleet peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| fleet ref | str | 10 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| quantity | int | 9 |
| line count | int | 5 |
| treaty ref | str | 12 |
| container count | int | 5 |
| currency code | code | 3 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
