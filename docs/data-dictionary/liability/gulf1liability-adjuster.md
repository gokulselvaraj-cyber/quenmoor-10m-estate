# Gulf1Liability Adjuster

Every change to a gulf1liability adjuster is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf1liability adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| liability ref | str | 12 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| status code | code | 3 |

Owner: Operations team.
