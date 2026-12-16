# Iberia Broker Instalment

The iberia broker instalment is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia broker instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| broker ref | str | 12 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| effective date | date | 8 |
| status code | code | 3 |
| treaty ref | str | 12 |
| insured name | str | 60 |

Owner: Operations team.
