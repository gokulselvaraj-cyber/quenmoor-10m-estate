# Iberia1Hull Route

Every change to a iberia1hull route is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia1hull route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| hull ref | str | 10 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Finance team.
