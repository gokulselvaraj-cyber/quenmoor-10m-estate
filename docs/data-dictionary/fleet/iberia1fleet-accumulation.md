# Iberia1Fleet Accumulation

Every change to a iberia1fleet accumulation is written to the audit table with the user id and a timestamp.
Every change to a iberia1fleet accumulation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| fleet ref | str | 12 |
| priority | int | 3 |
| gross amount | dec | 15 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| contact email | str | 80 |

Owner: Claims team.
