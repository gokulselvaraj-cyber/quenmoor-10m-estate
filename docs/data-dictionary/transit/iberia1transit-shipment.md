# Iberia1Transit Shipment

The nightly batch picks up open iberia1transit shipment records and carries them into the bordereau extract.
The nightly batch picks up open iberia1transit shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| transit ref | str | 16 |
| approved flag | bool | 1 |
| container count | int | 5 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| created by | str | 12 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| treaty ref | str | 12 |

Owner: Finance team.
