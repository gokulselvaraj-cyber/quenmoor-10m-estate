# Amer Offshore Shipment

Finance reconciles the amer offshore shipment totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer offshore shipment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| offshore ref | str | 12 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| priority | int | 3 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| expiry date | date | 8 |

Owner: Operations team.
