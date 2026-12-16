# Nordic1Marine Slip

The nightly batch picks up open nordic1marine slip records and carries them into the bordereau extract.
Every change to a nordic1marine slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| marine ref | str | 10 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| peril code | code | 4 |

Owner: Operations team.
