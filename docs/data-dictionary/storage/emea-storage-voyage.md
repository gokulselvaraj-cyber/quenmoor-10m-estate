# Emea Storage Voyage

Every change to a emea storage voyage is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea storage voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| storage ref | str | 10 |
| updated ts | ts | 26 |
| country code | code | 2 |
| vessel name | str | 40 |
| container count | int | 5 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |

Owner: Finance team.
