# Amer Transit Accumulation

Every change to a amer transit accumulation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer transit accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| transit ref | str | 12 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| status code | code | 3 |
| created ts | ts | 26 |
| contact email | str | 80 |
| broker ref | str | 14 |
| effective date | date | 8 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
