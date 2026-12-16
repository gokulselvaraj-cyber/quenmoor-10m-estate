# Transit Rate

The transit rate is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the transit rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| transit ref | str | 10 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| country code | code | 2 |
| line count | int | 5 |
| effective date | date | 8 |

Owner: Claims team.
