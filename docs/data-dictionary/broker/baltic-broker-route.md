# Baltic Broker Route

Underwriting authority limits apply to the baltic broker route; amounts above the limit go to a referral queue.
Finance reconciles the baltic broker route totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| broker ref | str | 16 |
| insured name | str | 60 |
| priority | int | 3 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| currency code | code | 3 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| created by | str | 12 |

Owner: Claims team.
