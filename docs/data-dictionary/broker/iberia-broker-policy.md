# Iberia Broker Policy

The nightly batch picks up open iberia broker policy records and carries them into the bordereau extract.
The iberia broker policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| broker ref | str | 16 |
| insured name | str | 60 |
| created ts | ts | 26 |
| status code | code | 3 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |

Owner: Reinsurance team.
