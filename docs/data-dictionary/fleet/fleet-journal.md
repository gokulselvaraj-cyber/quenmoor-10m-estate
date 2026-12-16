# Fleet Journal

The fleet journal is created when the broker binds cover and is closed once the final settlement is posted.
The fleet journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| fleet ref | str | 10 |
| created by | str | 12 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| insured name | str | 60 |

Owner: Reinsurance team.
