# Iberia Broker Inspection

The iberia broker inspection is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia broker inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| broker ref | str | 16 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| quantity | int | 9 |

Owner: Operations team.
