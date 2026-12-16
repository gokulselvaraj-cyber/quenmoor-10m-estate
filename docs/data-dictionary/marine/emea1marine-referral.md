# Emea1Marine Referral

The emea1marine referral is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea1marine referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| marine ref | str | 10 |
| created by | str | 12 |
| remarks | str | 120 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| container count | int | 5 |
| created ts | ts | 26 |
| insured name | str | 60 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| settlement date | date | 8 |

Owner: Underwriting team.
