# Nordic Hull Coverage

The nightly batch picks up open nordic hull coverage records and carries them into the bordereau extract.
Every change to a nordic hull coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| hull ref | str | 10 |
| container count | int | 5 |
| settlement date | date | 8 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |

Owner: Operations team.
