# Broker Bordereau

Every change to a broker bordereau is written to the audit table with the user id and a timestamp.
The nightly batch picks up open broker bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| broker ref | str | 10 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| priority | int | 3 |

Owner: Claims team.
