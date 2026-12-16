# Emea Project Recovery

The emea project recovery is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea project recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| project ref | str | 16 |
| gross amount | dec | 15 |
| created by | str | 12 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| approved flag | bool | 1 |

Owner: Claims team.
