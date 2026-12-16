# Apac1Broker Settlement

The apac1broker settlement is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac1broker settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| broker ref | str | 10 |
| country code | code | 2 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| port of discharge | str | 5 |

Owner: Operations team.
