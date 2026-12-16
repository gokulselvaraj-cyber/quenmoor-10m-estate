# Emea Inland Inspection

Finance reconciles the emea inland inspection totals against the ledger at the end of each period.
The emea inland inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| inland ref | str | 16 |
| insured name | str | 60 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| quantity | int | 9 |
| priority | int | 3 |
| vessel name | str | 40 |
| currency code | code | 3 |

Owner: Claims team.
