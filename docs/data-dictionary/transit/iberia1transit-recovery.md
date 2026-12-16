# Iberia1Transit Recovery

The nightly batch picks up open iberia1transit recovery records and carries them into the bordereau extract.
The iberia1transit recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| transit ref | str | 12 |
| peril code | code | 4 |
| created ts | ts | 26 |
| status code | code | 3 |
| insured name | str | 60 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| tax amount | dec | 13 |

Owner: Claims team.
