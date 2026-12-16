# Gulf Marine Referral

The gulf marine referral is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf marine referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| marine ref | str | 16 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| line count | int | 5 |
| insured name | str | 60 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| approved flag | bool | 1 |

Owner: Underwriting team.
