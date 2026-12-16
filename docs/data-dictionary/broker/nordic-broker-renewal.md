# Nordic Broker Renewal

Finance reconciles the nordic broker renewal totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic broker renewal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| broker ref | str | 16 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| container count | int | 5 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| created by | str | 12 |

Owner: Operations team.
