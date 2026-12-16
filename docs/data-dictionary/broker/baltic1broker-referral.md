# Baltic1Broker Referral

Finance reconciles the baltic1broker referral totals against the ledger at the end of each period.
Every change to a baltic1broker referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| broker ref | str | 12 |
| port of loading | str | 5 |
| status code | code | 3 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| remarks | str | 120 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| net amount | dec | 15 |

Owner: Claims team.
