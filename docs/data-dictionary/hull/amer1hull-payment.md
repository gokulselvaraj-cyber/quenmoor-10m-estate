# Amer1Hull Payment

Every change to a amer1hull payment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1hull payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| hull ref | str | 10 |
| port of loading | str | 5 |
| country code | code | 2 |
| port of discharge | str | 5 |
| created by | str | 12 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |

Owner: Finance team.
