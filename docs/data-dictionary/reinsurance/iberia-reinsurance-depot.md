# Iberia Reinsurance Depot

The iberia reinsurance depot is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia reinsurance depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| reinsurance ref | str | 10 |
| container count | int | 5 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| insured name | str | 60 |

Owner: Underwriting team.
