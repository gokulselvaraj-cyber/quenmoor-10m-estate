# Iberia Storage Payment

Finance reconciles the iberia storage payment totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia storage payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| storage ref | str | 16 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| net amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Claims team.
