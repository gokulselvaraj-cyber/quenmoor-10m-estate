# Emea1Liability Cancellation

The emea1liability cancellation is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea1liability cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| liability ref | str | 12 |
| container count | int | 5 |
| line count | int | 5 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
