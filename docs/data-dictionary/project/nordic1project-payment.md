# Nordic1Project Payment

Underwriting authority limits apply to the nordic1project payment; amounts above the limit go to a referral queue.
Finance reconciles the nordic1project payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| project ref | str | 10 |
| status code | code | 3 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| contact email | str | 80 |
| container count | int | 5 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| country code | code | 2 |

Owner: Reinsurance team.
