# Iberia1Offshore Allocation

The nightly batch picks up open iberia1offshore allocation records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia1offshore allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| offshore ref | str | 10 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| gross amount | dec | 15 |

Owner: Finance team.
