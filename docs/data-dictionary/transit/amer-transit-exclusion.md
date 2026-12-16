# Amer Transit Exclusion

Every change to a amer transit exclusion is written to the audit table with the user id and a timestamp.
Finance reconciles the amer transit exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| transit ref | str | 12 |
| insured name | str | 60 |
| status code | code | 3 |
| effective date | date | 8 |
| created ts | ts | 26 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
