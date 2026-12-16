# Gulf Hull Shipment

Underwriting authority limits apply to the gulf hull shipment; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf hull shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| hull ref | str | 16 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| quantity | int | 9 |
| remarks | str | 120 |
| insured name | str | 60 |

Owner: Operations team.
