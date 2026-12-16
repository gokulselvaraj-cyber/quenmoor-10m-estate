# Baltic Transit Currency

Every change to a baltic transit currency is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic transit currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| transit ref | str | 10 |
| gross amount | dec | 15 |
| status code | code | 3 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| container count | int | 5 |

Owner: Underwriting team.
