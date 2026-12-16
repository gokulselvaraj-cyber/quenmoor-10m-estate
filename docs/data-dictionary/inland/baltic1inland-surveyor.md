# Baltic1Inland Surveyor

The nightly batch picks up open baltic1inland surveyor records and carries them into the bordereau extract.
Every change to a baltic1inland surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| inland ref | str | 12 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| status code | code | 3 |
| rate pct | dec | 7 |
| country code | code | 2 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Operations team.
