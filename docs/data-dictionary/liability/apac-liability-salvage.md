# Apac Liability Salvage

The apac liability salvage is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac liability salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| liability ref | str | 10 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| container count | int | 5 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| net amount | dec | 15 |
| peril code | code | 4 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Claims team.
