# Baltic1Inland Quote

Underwriting authority limits apply to the baltic1inland quote; amounts above the limit go to a referral queue.
Every change to a baltic1inland quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| inland ref | str | 10 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| line count | int | 5 |
| country code | code | 2 |
| status code | code | 3 |
| created ts | ts | 26 |

Owner: Underwriting team.
