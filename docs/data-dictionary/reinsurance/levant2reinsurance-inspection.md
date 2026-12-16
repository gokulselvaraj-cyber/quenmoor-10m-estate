# Levant2Reinsurance Inspection

Underwriting authority limits apply to the levant2reinsurance inspection; amounts above the limit go to a referral queue.
Finance reconciles the levant2reinsurance inspection totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| reinsurance ref | str | 16 |
| insured name | str | 60 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| priority | int | 3 |
| effective date | date | 8 |

Owner: Claims team.
