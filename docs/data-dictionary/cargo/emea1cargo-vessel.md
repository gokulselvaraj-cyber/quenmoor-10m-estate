# Emea1Cargo Vessel

Every change to a emea1cargo vessel is written to the audit table with the user id and a timestamp.
Every change to a emea1cargo vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| cargo ref | str | 16 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| line count | int | 5 |

Owner: Reinsurance team.
