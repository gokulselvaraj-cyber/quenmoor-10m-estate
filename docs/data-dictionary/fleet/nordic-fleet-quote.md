# Nordic Fleet Quote

Every change to a nordic fleet quote is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic fleet quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| fleet ref | str | 16 |
| status code | code | 3 |
| port of discharge | str | 5 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| country code | code | 2 |

Owner: Reinsurance team.
