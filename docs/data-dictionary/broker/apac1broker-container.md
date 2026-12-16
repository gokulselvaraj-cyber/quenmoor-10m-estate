# Apac1Broker Container

The apac1broker container is created when the broker binds cover and is closed once the final settlement is posted.
The apac1broker container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| broker ref | str | 12 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| status code | code | 3 |
| cargo class | code | 4 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| effective date | date | 8 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |

Owner: Claims team.
