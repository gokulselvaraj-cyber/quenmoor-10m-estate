# Emea1Reinsurance Invoice

The nightly batch picks up open emea1reinsurance invoice records and carries them into the bordereau extract.
The emea1reinsurance invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| reinsurance ref | str | 10 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| effective date | date | 8 |
| container count | int | 5 |

Owner: Finance team.
