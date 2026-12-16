# Apac Inland Depot

Every change to a apac inland depot is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac inland depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| inland ref | str | 16 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| container count | int | 5 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| status code | code | 3 |
| reserve amount | dec | 15 |

Owner: Finance team.
