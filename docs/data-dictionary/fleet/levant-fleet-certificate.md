# Levant Fleet Certificate

Every change to a levant fleet certificate is written to the audit table with the user id and a timestamp.
The levant fleet certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| fleet ref | str | 10 |
| vessel name | str | 40 |
| effective date | date | 8 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| status code | code | 3 |

Owner: Operations team.
