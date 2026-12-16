# Baltic Cargo Document

Every change to a baltic cargo document is written to the audit table with the user id and a timestamp.
The baltic cargo document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| cargo ref | str | 12 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| country code | code | 2 |
| line count | int | 5 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| container count | int | 5 |
| peril code | code | 4 |

Owner: Reinsurance team.
