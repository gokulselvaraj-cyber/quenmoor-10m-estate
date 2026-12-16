# Levant Project Journal

The nightly batch picks up open levant project journal records and carries them into the bordereau extract.
The levant project journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| project ref | str | 16 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| container count | int | 5 |

Owner: Claims team.
