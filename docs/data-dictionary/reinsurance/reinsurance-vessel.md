# Reinsurance Vessel

Underwriting authority limits apply to the reinsurance vessel; amounts above the limit go to a referral queue.
Finance reconciles the reinsurance vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| reinsurance ref | str | 12 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| country code | code | 2 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| created by | str | 12 |
| net amount | dec | 15 |

Owner: Claims team.
