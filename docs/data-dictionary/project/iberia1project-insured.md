# Iberia1Project Insured

Every change to a iberia1project insured is written to the audit table with the user id and a timestamp.
The iberia1project insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| project ref | str | 10 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| created by | str | 12 |
| vessel name | str | 40 |
| contact email | str | 80 |
| insured name | str | 60 |
| port of loading | str | 5 |

Owner: Underwriting team.
