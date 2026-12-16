# Gulf Inland Excess

The gulf inland excess is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf inland excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| inland ref | str | 16 |
| priority | int | 3 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| port of loading | str | 5 |
| line count | int | 5 |
| contact email | str | 80 |

Owner: Reinsurance team.
