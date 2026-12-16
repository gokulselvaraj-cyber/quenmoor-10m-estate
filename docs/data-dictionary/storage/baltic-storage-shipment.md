# Baltic Storage Shipment

Finance reconciles the baltic storage shipment totals against the ledger at the end of each period.
Every change to a baltic storage shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| storage ref | str | 10 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| insured name | str | 60 |
| created by | str | 12 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| broker ref | str | 14 |

Owner: Reinsurance team.
