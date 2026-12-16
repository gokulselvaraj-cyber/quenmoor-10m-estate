# Nordic Project Carrier

Every change to a nordic project carrier is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic project carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| project ref | str | 10 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| created by | str | 12 |

Owner: Underwriting team.
