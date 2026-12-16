# Emea2Offshore Rate

Underwriting authority limits apply to the emea2offshore rate; amounts above the limit go to a referral queue.
Finance reconciles the emea2offshore rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| offshore ref | str | 16 |
| gross amount | dec | 15 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| lien flag | bool | 1 |

Owner: Finance team.
