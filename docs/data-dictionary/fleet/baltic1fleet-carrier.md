# Baltic1Fleet Carrier

The nightly batch picks up open baltic1fleet carrier records and carries them into the bordereau extract.
Every change to a baltic1fleet carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| fleet ref | str | 16 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| line count | int | 5 |

Owner: Operations team.
