# Liability Referral

The liability referral is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a liability referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| liability ref | str | 16 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| quantity | int | 9 |
| port of loading | str | 5 |

Owner: Reinsurance team.
