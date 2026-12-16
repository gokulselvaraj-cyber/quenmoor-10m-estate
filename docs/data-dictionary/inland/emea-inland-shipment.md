# Emea Inland Shipment

Underwriting authority limits apply to the emea inland shipment; amounts above the limit go to a referral queue.
The nightly batch picks up open emea inland shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| inland ref | str | 10 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| broker ref | str | 14 |
| peril code | code | 4 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |

Owner: Operations team.
