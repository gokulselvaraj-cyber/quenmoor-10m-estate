# Iberia1Offshore Shipment

Underwriting authority limits apply to the iberia1offshore shipment; amounts above the limit go to a referral queue.
Finance reconciles the iberia1offshore shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| offshore ref | str | 12 |
| updated ts | ts | 26 |
| line count | int | 5 |
| peril code | code | 4 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |

Owner: Claims team.
