# Iberia1Project Journal

The nightly batch picks up open iberia1project journal records and carries them into the bordereau extract.
The iberia1project journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| project ref | str | 16 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| status code | code | 3 |
| created ts | ts | 26 |
| priority | int | 3 |
| line count | int | 5 |
| cargo class | code | 4 |
| remarks | str | 120 |
| voyage ref | str | 16 |

Owner: Operations team.
