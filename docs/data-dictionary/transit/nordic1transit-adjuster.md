# Nordic1Transit Adjuster

Every change to a nordic1transit adjuster is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1transit adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| transit ref | str | 10 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| cargo class | code | 4 |
| country code | code | 2 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |

Owner: Finance team.
