# Apac1Fleet Accumulation

The nightly batch picks up open apac1fleet accumulation records and carries them into the bordereau extract.
The apac1fleet accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| fleet ref | str | 12 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| remarks | str | 120 |
| insured name | str | 60 |
| net amount | dec | 15 |
| line count | int | 5 |
| expiry date | date | 8 |
| voyage ref | str | 16 |

Owner: Operations team.
