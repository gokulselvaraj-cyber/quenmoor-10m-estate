# Baltic1Marine Recovery

Underwriting authority limits apply to the baltic1marine recovery; amounts above the limit go to a referral queue.
Finance reconciles the baltic1marine recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| marine ref | str | 12 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| priority | int | 3 |
| vessel name | str | 40 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
