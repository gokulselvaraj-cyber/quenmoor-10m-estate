# Amer1Inland Document

Underwriting authority limits apply to the amer1inland document; amounts above the limit go to a referral queue.
Every change to a amer1inland document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| inland ref | str | 16 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| container count | int | 5 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| remarks | str | 120 |
| settlement date | date | 8 |

Owner: Operations team.
