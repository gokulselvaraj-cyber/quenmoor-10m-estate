# Apac1Hull Hold

The apac1hull hold is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac1hull hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| hull ref | str | 16 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| remarks | str | 120 |
| cargo class | code | 4 |
| status code | code | 3 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
