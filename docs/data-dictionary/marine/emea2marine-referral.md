# Emea2Marine Referral

The nightly batch picks up open emea2marine referral records and carries them into the bordereau extract.
Every change to a emea2marine referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| marine ref | str | 10 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| line count | int | 5 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| cargo class | code | 4 |
| updated ts | ts | 26 |

Owner: Claims team.
