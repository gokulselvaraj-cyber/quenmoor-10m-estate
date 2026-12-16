# Iberia Broker Carrier

The iberia broker carrier is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia broker carrier records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| broker ref | str | 12 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| effective date | date | 8 |
| line count | int | 5 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
