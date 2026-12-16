# Nordic1Broker Container

Underwriting authority limits apply to the nordic1broker container; amounts above the limit go to a referral queue.
Every change to a nordic1broker container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| broker ref | str | 16 |
| line count | int | 5 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| country code | code | 2 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Finance team.
