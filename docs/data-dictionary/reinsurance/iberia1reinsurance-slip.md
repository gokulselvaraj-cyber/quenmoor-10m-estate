# Iberia1Reinsurance Slip

The nightly batch picks up open iberia1reinsurance slip records and carries them into the bordereau extract.
The iberia1reinsurance slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| reinsurance ref | str | 16 |
| peril code | code | 4 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| status code | code | 3 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| settlement date | date | 8 |

Owner: Reinsurance team.
