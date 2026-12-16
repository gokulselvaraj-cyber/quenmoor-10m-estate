# Emea Broker Inspection

Finance reconciles the emea broker inspection totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea broker inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| broker ref | str | 10 |
| insured name | str | 60 |
| quantity | int | 9 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| status code | code | 3 |
| treaty ref | str | 12 |
| country code | code | 2 |
| gross amount | dec | 15 |

Owner: Claims team.
