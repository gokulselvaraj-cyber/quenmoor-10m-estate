# Baltic Hull Shipment

Finance reconciles the baltic hull shipment totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic hull shipment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| hull ref | str | 12 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| status code | code | 3 |
| approved flag | bool | 1 |
| container count | int | 5 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
