# Emea Storage Exposure

The emea storage exposure is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea storage exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| storage ref | str | 10 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| created by | str | 12 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
