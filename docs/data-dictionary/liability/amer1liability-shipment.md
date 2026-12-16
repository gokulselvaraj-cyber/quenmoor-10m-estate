# Amer1Liability Shipment

Finance reconciles the amer1liability shipment totals against the ledger at the end of each period.
Every change to a amer1liability shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| liability ref | str | 16 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| expiry date | date | 8 |
| effective date | date | 8 |

Owner: Underwriting team.
