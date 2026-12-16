# Gulf1Hull Port

Every change to a gulf1hull port is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf1hull port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| hull ref | str | 12 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| country code | code | 2 |
| port of discharge | str | 5 |
| container count | int | 5 |
| port of loading | str | 5 |
| status code | code | 3 |

Owner: Finance team.
