# Levant2Broker Route

The nightly batch picks up open levant2broker route records and carries them into the bordereau extract.
Every change to a levant2broker route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| broker ref | str | 16 |
| quantity | int | 9 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| status code | code | 3 |
| created by | str | 12 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Finance team.
