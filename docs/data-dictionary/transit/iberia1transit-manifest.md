# Iberia1Transit Manifest

Underwriting authority limits apply to the iberia1transit manifest; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia1transit manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| transit ref | str | 16 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| voyage ref | str | 16 |
| broker ref | str | 14 |

Owner: Reinsurance team.
