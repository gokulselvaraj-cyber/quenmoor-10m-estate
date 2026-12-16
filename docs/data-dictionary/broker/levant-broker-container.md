# Levant Broker Container

The levant broker container is created when the broker binds cover and is closed once the final settlement is posted.
The levant broker container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| broker ref | str | 10 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| cargo class | code | 4 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| priority | int | 3 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| created by | str | 12 |

Owner: Underwriting team.
