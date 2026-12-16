# Nordic1Fleet Premium

The nordic1fleet premium is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1fleet premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| fleet ref | str | 10 |
| contact email | str | 80 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| cargo class | code | 4 |
| remarks | str | 120 |
| container count | int | 5 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| effective date | date | 8 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
