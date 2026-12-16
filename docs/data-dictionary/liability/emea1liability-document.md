# Emea1Liability Document

The nightly batch picks up open emea1liability document records and carries them into the bordereau extract.
The emea1liability document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| liability ref | str | 10 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
