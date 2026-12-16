# Iberia Reinsurance Cancellation

The iberia reinsurance cancellation is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia reinsurance cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| reinsurance ref | str | 10 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| priority | int | 3 |
| line count | int | 5 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |

Owner: Claims team.
