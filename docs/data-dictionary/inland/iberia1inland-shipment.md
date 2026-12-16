# Iberia1Inland Shipment

Underwriting authority limits apply to the iberia1inland shipment; amounts above the limit go to a referral queue.
Every change to a iberia1inland shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| inland ref | str | 16 |
| created by | str | 12 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| remarks | str | 120 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| deductible amount | dec | 15 |

Owner: Finance team.
