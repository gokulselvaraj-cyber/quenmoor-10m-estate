# Iberia Project Allocation

The nightly batch picks up open iberia project allocation records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia project allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| project ref | str | 16 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| container count | int | 5 |

Owner: Claims team.
