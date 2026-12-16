# Gulf Hull Currency

Every change to a gulf hull currency is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf hull currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| hull ref | str | 12 |
| priority | int | 3 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |

Owner: Underwriting team.
