# Apac1Project Coverage

Underwriting authority limits apply to the apac1project coverage; amounts above the limit go to a referral queue.
Every change to a apac1project coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| project ref | str | 12 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| created by | str | 12 |
| container count | int | 5 |

Owner: Underwriting team.
