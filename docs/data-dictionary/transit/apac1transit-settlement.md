# Apac1Transit Settlement

Every change to a apac1transit settlement is written to the audit table with the user id and a timestamp.
The apac1transit settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| transit ref | str | 12 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| net amount | dec | 15 |

Owner: Claims team.
