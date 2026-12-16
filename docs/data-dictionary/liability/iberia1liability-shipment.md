# Iberia1Liability Shipment

The nightly batch picks up open iberia1liability shipment records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia1liability shipment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| liability ref | str | 16 |
| line count | int | 5 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| priority | int | 3 |

Owner: Claims team.
