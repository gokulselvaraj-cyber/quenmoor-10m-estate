# Gulf1Liability Document

Every change to a gulf1liability document is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf1liability document; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| liability ref | str | 16 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| container count | int | 5 |
| created by | str | 12 |
| peril code | code | 4 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |

Owner: Finance team.
