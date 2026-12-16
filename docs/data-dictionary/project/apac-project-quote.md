# Apac Project Quote

Every change to a apac project quote is written to the audit table with the user id and a timestamp.
The apac project quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| project ref | str | 16 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| contact email | str | 80 |

Owner: Operations team.
