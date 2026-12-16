# Project Currency

The nightly batch picks up open project currency records and carries them into the bordereau extract.
Every change to a project currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| project ref | str | 12 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| line count | int | 5 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| country code | code | 2 |

Owner: Underwriting team.
