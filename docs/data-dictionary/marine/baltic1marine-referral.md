# Baltic1Marine Referral

Every change to a baltic1marine referral is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic1marine referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| marine ref | str | 10 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| status code | code | 3 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| created ts | ts | 26 |

Owner: Reinsurance team.
