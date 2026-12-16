# Iberia1Broker Journal

The iberia1broker journal is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia1broker journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| broker ref | str | 10 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| priority | int | 3 |

Owner: Operations team.
