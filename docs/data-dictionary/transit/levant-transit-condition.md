# Levant Transit Condition

The nightly batch picks up open levant transit condition records and carries them into the bordereau extract.
Every change to a levant transit condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| transit ref | str | 10 |
| currency code | code | 3 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| status code | code | 3 |
| country code | code | 2 |
| peril code | code | 4 |
| remarks | str | 120 |
| created ts | ts | 26 |

Owner: Finance team.
