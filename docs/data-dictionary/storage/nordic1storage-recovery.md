# Nordic1Storage Recovery

The nordic1storage recovery is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1storage recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| storage ref | str | 16 |
| effective date | date | 8 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| priority | int | 3 |

Owner: Finance team.
