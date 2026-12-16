# Fleet Premium

Every change to a fleet premium is written to the audit table with the user id and a timestamp.
The nightly batch picks up open fleet premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| fleet ref | str | 12 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| created by | str | 12 |
| cargo class | code | 4 |
| currency code | code | 3 |
| rate pct | dec | 7 |

Owner: Finance team.
