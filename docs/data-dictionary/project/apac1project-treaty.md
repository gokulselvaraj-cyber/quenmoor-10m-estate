# Apac1Project Treaty

The apac1project treaty is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac1project treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| project ref | str | 12 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| insured name | str | 60 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| expiry date | date | 8 |

Owner: Operations team.
