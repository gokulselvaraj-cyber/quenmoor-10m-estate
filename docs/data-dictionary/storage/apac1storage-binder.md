# Apac1Storage Binder

The nightly batch picks up open apac1storage binder records and carries them into the bordereau extract.
The apac1storage binder is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| storage ref | str | 12 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| net amount | dec | 15 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| effective date | date | 8 |

Owner: Operations team.
