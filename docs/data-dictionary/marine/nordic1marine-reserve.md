# Nordic1Marine Reserve

The nightly batch picks up open nordic1marine reserve records and carries them into the bordereau extract.
Every change to a nordic1marine reserve is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| marine ref | str | 12 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| priority | int | 3 |

Owner: Claims team.
