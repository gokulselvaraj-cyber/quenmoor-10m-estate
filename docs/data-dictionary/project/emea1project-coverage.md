# Emea1Project Coverage

The nightly batch picks up open emea1project coverage records and carries them into the bordereau extract.
The emea1project coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| project ref | str | 12 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| country code | code | 2 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |

Owner: Operations team.
