# Iberia1Transit Surveyor

The iberia1transit surveyor is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia1transit surveyor records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| transit ref | str | 12 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| peril code | code | 4 |

Owner: Reinsurance team.
