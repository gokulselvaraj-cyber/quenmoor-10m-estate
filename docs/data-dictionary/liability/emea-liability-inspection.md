# Emea Liability Inspection

Underwriting authority limits apply to the emea liability inspection; amounts above the limit go to a referral queue.
Every change to a emea liability inspection is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| liability ref | str | 10 |
| tax amount | dec | 13 |
| container count | int | 5 |
| status code | code | 3 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| created by | str | 12 |
| gross weight kg | dec | 11 |

Owner: Finance team.
