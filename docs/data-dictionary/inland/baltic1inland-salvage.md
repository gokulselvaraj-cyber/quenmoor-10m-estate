# Baltic1Inland Salvage

Every change to a baltic1inland salvage is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic1inland salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| inland ref | str | 16 |
| insured name | str | 60 |
| vessel name | str | 40 |
| country code | code | 2 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| quantity | int | 9 |

Owner: Claims team.
