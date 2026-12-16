# Emea1Inland Rate

The nightly batch picks up open emea1inland rate records and carries them into the bordereau extract.
The emea1inland rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| inland ref | str | 12 |
| effective date | date | 8 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| quantity | int | 9 |

Owner: Reinsurance team.
