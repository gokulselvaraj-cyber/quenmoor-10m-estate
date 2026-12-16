# Baltic1Liability Bordereau

The nightly batch picks up open baltic1liability bordereau records and carries them into the bordereau extract.
Every change to a baltic1liability bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| liability ref | str | 16 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| priority | int | 3 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |

Owner: Finance team.
