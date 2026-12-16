# Nordic1Storage Incident

The nordic1storage incident is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1storage incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| storage ref | str | 16 |
| quantity | int | 9 |
| country code | code | 2 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| contact email | str | 80 |
| container count | int | 5 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Underwriting team.
