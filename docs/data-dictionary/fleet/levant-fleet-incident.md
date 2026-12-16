# Levant Fleet Incident

Every change to a levant fleet incident is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant fleet incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| fleet ref | str | 10 |
| status code | code | 3 |
| gross amount | dec | 15 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| effective date | date | 8 |

Owner: Finance team.
