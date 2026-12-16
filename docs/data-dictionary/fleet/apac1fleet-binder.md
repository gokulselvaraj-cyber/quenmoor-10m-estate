# Apac1Fleet Binder

Every change to a apac1fleet binder is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac1fleet binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| fleet ref | str | 12 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| created by | str | 12 |

Owner: Reinsurance team.
