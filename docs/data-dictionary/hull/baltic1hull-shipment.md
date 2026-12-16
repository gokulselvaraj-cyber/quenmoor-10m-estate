# Baltic1Hull Shipment

The nightly batch picks up open baltic1hull shipment records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic1hull shipment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| hull ref | str | 16 |
| created by | str | 12 |
| status code | code | 3 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| container count | int | 5 |
| insured name | str | 60 |
| tax amount | dec | 13 |

Owner: Claims team.
