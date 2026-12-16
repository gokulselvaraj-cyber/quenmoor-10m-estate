# Iberia1Reinsurance Route

The iberia1reinsurance route is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia1reinsurance route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| reinsurance ref | str | 12 |
| net amount | dec | 15 |
| status code | code | 3 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| line count | int | 5 |

Owner: Reinsurance team.
