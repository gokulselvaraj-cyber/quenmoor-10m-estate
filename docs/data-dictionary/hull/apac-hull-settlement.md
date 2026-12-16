# Apac Hull Settlement

The nightly batch picks up open apac hull settlement records and carries them into the bordereau extract.
The nightly batch picks up open apac hull settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| hull ref | str | 10 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| status code | code | 3 |
| priority | int | 3 |
| remarks | str | 120 |
| currency code | code | 3 |

Owner: Underwriting team.
