# Baltic1Inland Cancellation

Every change to a baltic1inland cancellation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic1inland cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| inland ref | str | 16 |
| contact email | str | 80 |
| priority | int | 3 |
| cargo class | code | 4 |
| insured name | str | 60 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| cancelled flag | bool | 1 |

Owner: Claims team.
