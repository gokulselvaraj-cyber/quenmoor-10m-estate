# Emea1Hull Allocation

Finance reconciles the emea1hull allocation totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea1hull allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| hull ref | str | 12 |
| peril code | code | 4 |
| country code | code | 2 |
| container count | int | 5 |
| gross amount | dec | 15 |
| status code | code | 3 |
| priority | int | 3 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| contact email | str | 80 |
| reserve amount | dec | 15 |

Owner: Claims team.
