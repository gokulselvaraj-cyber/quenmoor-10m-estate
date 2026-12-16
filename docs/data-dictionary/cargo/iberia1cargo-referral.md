# Iberia1Cargo Referral

The iberia1cargo referral is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia1cargo referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| cargo ref | str | 10 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| quantity | int | 9 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| contact email | str | 80 |

Owner: Claims team.
