# Apac1Fleet Shipment

The nightly batch picks up open apac1fleet shipment records and carries them into the bordereau extract.
The nightly batch picks up open apac1fleet shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| fleet ref | str | 16 |
| expiry date | date | 8 |
| line count | int | 5 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| container count | int | 5 |
| status code | code | 3 |

Owner: Claims team.
