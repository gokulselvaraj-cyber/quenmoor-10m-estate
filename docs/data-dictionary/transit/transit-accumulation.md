# Transit Accumulation

The nightly batch picks up open transit accumulation records and carries them into the bordereau extract.
The transit accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| transit ref | str | 12 |
| line count | int | 5 |
| broker ref | str | 14 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |

Owner: Reinsurance team.
