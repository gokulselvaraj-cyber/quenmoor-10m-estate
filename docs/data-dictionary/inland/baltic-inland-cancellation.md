# Baltic Inland Cancellation

The baltic inland cancellation is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic inland cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| inland ref | str | 16 |
| peril code | code | 4 |
| line count | int | 5 |
| priority | int | 3 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| net amount | dec | 15 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
