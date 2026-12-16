# Levant Offshore Premium

Every change to a levant offshore premium is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant offshore premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| offshore ref | str | 10 |
| status code | code | 3 |
| peril code | code | 4 |
| container count | int | 5 |
| cargo class | code | 4 |
| created by | str | 12 |
| line count | int | 5 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| rate pct | dec | 7 |

Owner: Claims team.
