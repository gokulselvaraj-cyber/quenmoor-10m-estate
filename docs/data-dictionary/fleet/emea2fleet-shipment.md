# Emea2Fleet Shipment

Finance reconciles the emea2fleet shipment totals against the ledger at the end of each period.
The nightly batch picks up open emea2fleet shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| fleet ref | str | 12 |
| country code | code | 2 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| net amount | dec | 15 |

Owner: Claims team.
