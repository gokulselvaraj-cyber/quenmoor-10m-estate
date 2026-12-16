# Levant2Reinsurance Policy

The levant2reinsurance policy is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant2reinsurance policy totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| reinsurance ref | str | 10 |
| cargo class | code | 4 |
| container count | int | 5 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| expiry date | date | 8 |
| broker ref | str | 14 |

Owner: Claims team.
