# Levant2Storage Cancellation

The levant2storage cancellation is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant2storage cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| storage ref | str | 16 |
| container count | int | 5 |
| country code | code | 2 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| port of loading | str | 5 |

Owner: Underwriting team.
