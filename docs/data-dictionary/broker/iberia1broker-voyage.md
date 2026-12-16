# Iberia1Broker Voyage

Every change to a iberia1broker voyage is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia1broker voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| broker ref | str | 12 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| container count | int | 5 |
| currency code | code | 3 |
| effective date | date | 8 |
| net amount | dec | 15 |
| country code | code | 2 |
| line count | int | 5 |
| insured name | str | 60 |

Owner: Reinsurance team.
