# Iberia Fleet Coverage

Every change to a iberia fleet coverage is written to the audit table with the user id and a timestamp.
The iberia fleet coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| fleet ref | str | 10 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| container count | int | 5 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| priority | int | 3 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |

Owner: Claims team.
