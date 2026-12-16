# Levant2Broker Shipment

Underwriting authority limits apply to the levant2broker shipment; amounts above the limit go to a referral queue.
Finance reconciles the levant2broker shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| broker ref | str | 12 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| status code | code | 3 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| created by | str | 12 |
| peril code | code | 4 |
| insured name | str | 60 |

Owner: Reinsurance team.
