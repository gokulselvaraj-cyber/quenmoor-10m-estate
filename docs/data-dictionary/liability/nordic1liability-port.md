# Nordic1Liability Port

Every change to a nordic1liability port is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1liability port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| liability ref | str | 10 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| container count | int | 5 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |

Owner: Claims team.
