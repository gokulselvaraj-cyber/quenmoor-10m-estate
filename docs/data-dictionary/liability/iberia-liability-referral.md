# Iberia Liability Referral

Every change to a iberia liability referral is written to the audit table with the user id and a timestamp.
The iberia liability referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| liability ref | str | 16 |
| container count | int | 5 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| line count | int | 5 |
| settlement date | date | 8 |
| priority | int | 3 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
