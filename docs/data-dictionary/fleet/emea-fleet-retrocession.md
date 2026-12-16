# Emea Fleet Retrocession

The emea fleet retrocession is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea fleet retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| fleet ref | str | 10 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| insured name | str | 60 |
| contact email | str | 80 |
| broker ref | str | 14 |
| effective date | date | 8 |
| cargo class | code | 4 |

Owner: Operations team.
