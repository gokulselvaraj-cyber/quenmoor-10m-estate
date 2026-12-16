# Amer Storage Coverage

The amer storage coverage is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer storage coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| storage ref | str | 12 |
| quantity | int | 9 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
