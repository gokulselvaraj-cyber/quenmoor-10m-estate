# Emea1Marine Inspection

Every change to a emea1marine inspection is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea1marine inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| marine ref | str | 10 |
| insured name | str | 60 |
| status code | code | 3 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| created ts | ts | 26 |

Owner: Operations team.
