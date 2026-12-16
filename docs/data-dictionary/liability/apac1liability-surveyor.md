# Apac1Liability Surveyor

The apac1liability surveyor is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac1liability surveyor records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| liability ref | str | 10 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| priority | int | 3 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
