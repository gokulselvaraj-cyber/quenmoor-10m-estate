# Iberia Transit Recovery

Underwriting authority limits apply to the iberia transit recovery; amounts above the limit go to a referral queue.
Every change to a iberia transit recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| transit ref | str | 12 |
| status code | code | 3 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| country code | code | 2 |

Owner: Operations team.
