# Amer1Broker Shipment

The nightly batch picks up open amer1broker shipment records and carries them into the bordereau extract.
Every change to a amer1broker shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| broker ref | str | 16 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Operations team.
