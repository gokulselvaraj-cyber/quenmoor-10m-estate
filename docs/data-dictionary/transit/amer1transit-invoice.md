# Amer1Transit Invoice

The amer1transit invoice is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer1transit invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| transit ref | str | 12 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| line count | int | 5 |
| quantity | int | 9 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| status code | code | 3 |

Owner: Finance team.
