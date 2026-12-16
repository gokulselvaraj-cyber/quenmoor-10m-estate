# Levant2Project Depot

The nightly batch picks up open levant2project depot records and carries them into the bordereau extract.
Every change to a levant2project depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| project ref | str | 12 |
| created by | str | 12 |
| remarks | str | 120 |
| status code | code | 3 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |

Owner: Claims team.
