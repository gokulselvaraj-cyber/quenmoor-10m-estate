# Iberia Broker Coverage

The iberia broker coverage is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia broker coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| broker ref | str | 10 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| approved flag | bool | 1 |
| priority | int | 3 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| status code | code | 3 |
| cargo class | code | 4 |
| currency code | code | 3 |

Owner: Claims team.
