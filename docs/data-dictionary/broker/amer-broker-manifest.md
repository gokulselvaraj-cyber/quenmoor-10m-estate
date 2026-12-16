# Amer Broker Manifest

The nightly batch picks up open amer broker manifest records and carries them into the bordereau extract.
The nightly batch picks up open amer broker manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| broker ref | str | 16 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| line count | int | 5 |

Owner: Claims team.
