# Gulf1Hull Shipment

The nightly batch picks up open gulf1hull shipment records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf1hull shipment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| hull ref | str | 10 |
| treaty ref | str | 12 |
| priority | int | 3 |
| gross amount | dec | 15 |
| created by | str | 12 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| container count | int | 5 |
| tax amount | dec | 13 |

Owner: Underwriting team.
