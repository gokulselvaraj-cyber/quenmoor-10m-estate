# Gulf1Marine Renewal

Every change to a gulf1marine renewal is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf1marine renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| marine ref | str | 16 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| quantity | int | 9 |
| created by | str | 12 |
| currency code | code | 3 |
| peril code | code | 4 |

Owner: Finance team.
