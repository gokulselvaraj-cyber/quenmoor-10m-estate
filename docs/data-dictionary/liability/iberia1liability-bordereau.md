# Iberia1Liability Bordereau

Every change to a iberia1liability bordereau is written to the audit table with the user id and a timestamp.
The iberia1liability bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| liability ref | str | 10 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| insured name | str | 60 |
| broker ref | str | 14 |

Owner: Underwriting team.
