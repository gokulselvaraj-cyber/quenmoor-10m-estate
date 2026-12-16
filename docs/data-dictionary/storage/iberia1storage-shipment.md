# Iberia1Storage Shipment

The nightly batch picks up open iberia1storage shipment records and carries them into the bordereau extract.
Every change to a iberia1storage shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| storage ref | str | 12 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| port of loading | str | 5 |

Owner: Operations team.
