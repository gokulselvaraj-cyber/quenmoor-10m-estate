# Apac Marine Renewal

The apac marine renewal is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac marine renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| marine ref | str | 12 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| line count | int | 5 |

Owner: Claims team.
