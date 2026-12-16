# Iberia1Storage Manifest

The iberia1storage manifest is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia1storage manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| storage ref | str | 12 |
| broker ref | str | 14 |
| currency code | code | 3 |
| remarks | str | 120 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| container count | int | 5 |

Owner: Reinsurance team.
