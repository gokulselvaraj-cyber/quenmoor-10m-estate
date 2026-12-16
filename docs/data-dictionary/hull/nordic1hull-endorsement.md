# Nordic1Hull Endorsement

Every change to a nordic1hull endorsement is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1hull endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| hull ref | str | 10 |
| port of discharge | str | 5 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |

Owner: Underwriting team.
