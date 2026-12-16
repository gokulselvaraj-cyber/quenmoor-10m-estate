# Emea Storage Quote

Every change to a emea storage quote is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea storage quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| storage ref | str | 12 |
| line count | int | 5 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| gross amount | dec | 15 |
| country code | code | 2 |
| treaty ref | str | 12 |
| cargo class | code | 4 |

Owner: Operations team.
