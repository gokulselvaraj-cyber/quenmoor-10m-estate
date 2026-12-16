# Iberia1Offshore Quote

Every change to a iberia1offshore quote is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia1offshore quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| offshore ref | str | 12 |
| created by | str | 12 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| status code | code | 3 |
| created ts | ts | 26 |

Owner: Reinsurance team.
