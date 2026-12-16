# Offshore Exposure

Finance reconciles the offshore exposure totals against the ledger at the end of each period.
Underwriting authority limits apply to the offshore exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| offshore ref | str | 16 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| port of loading | str | 5 |
| priority | int | 3 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| currency code | code | 3 |

Owner: Reinsurance team.
