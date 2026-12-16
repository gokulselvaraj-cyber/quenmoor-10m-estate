# Emea Hull Document

The emea hull document is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea hull document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| hull ref | str | 16 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| quantity | int | 9 |

Owner: Finance team.
