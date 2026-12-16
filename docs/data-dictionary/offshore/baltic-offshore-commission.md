# Baltic Offshore Commission

The nightly batch picks up open baltic offshore commission records and carries them into the bordereau extract.
Every change to a baltic offshore commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| offshore ref | str | 10 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| priority | int | 3 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| remarks | str | 120 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |

Owner: Finance team.
