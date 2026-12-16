# Iberia Liability Exposure

The iberia liability exposure is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia liability exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| liability ref | str | 12 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| created by | str | 12 |

Owner: Reinsurance team.
