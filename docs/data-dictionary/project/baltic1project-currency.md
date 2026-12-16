# Baltic1Project Currency

Underwriting authority limits apply to the baltic1project currency; amounts above the limit go to a referral queue.
Every change to a baltic1project currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| project ref | str | 10 |
| container count | int | 5 |
| status code | code | 3 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| quantity | int | 9 |

Owner: Underwriting team.
