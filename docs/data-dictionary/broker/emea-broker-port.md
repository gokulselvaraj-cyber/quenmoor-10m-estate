# Emea Broker Port

Every change to a emea broker port is written to the audit table with the user id and a timestamp.
The emea broker port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| broker ref | str | 16 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| line count | int | 5 |
| created ts | ts | 26 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| approved flag | bool | 1 |

Owner: Finance team.
