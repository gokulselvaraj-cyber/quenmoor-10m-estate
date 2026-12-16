# Nordic Hull Carrier

Every change to a nordic hull carrier is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic hull carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| hull ref | str | 10 |
| container count | int | 5 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| created by | str | 12 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| status code | code | 3 |

Owner: Underwriting team.
