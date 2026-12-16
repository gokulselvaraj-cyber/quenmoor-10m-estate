# Apac Storage Renewal

The apac storage renewal is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac storage renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| storage ref | str | 16 |
| line count | int | 5 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| remarks | str | 120 |
| approved flag | bool | 1 |

Owner: Finance team.
