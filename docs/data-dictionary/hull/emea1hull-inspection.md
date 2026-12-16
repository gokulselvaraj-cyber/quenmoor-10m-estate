# Emea1Hull Inspection

Finance reconciles the emea1hull inspection totals against the ledger at the end of each period.
The emea1hull inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| hull ref | str | 10 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| container count | int | 5 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| effective date | date | 8 |

Owner: Claims team.
