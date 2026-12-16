# Iberia1Hull Manifest

Underwriting authority limits apply to the iberia1hull manifest; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia1hull manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| hull ref | str | 16 |
| lien flag | bool | 1 |
| container count | int | 5 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| effective date | date | 8 |

Owner: Claims team.
