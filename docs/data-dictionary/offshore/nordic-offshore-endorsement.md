# Nordic Offshore Endorsement

Every change to a nordic offshore endorsement is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic offshore endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| offshore ref | str | 16 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| currency code | code | 3 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| line count | int | 5 |

Owner: Finance team.
