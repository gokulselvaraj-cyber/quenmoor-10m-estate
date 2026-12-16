# Baltic Storage Coverage

Finance reconciles the baltic storage coverage totals against the ledger at the end of each period.
Every change to a baltic storage coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| storage ref | str | 10 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| container count | int | 5 |
| effective date | date | 8 |
| cargo class | code | 4 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| country code | code | 2 |

Owner: Underwriting team.
