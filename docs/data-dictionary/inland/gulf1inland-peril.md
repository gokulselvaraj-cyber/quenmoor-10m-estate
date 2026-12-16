# Gulf1Inland Peril

The nightly batch picks up open gulf1inland peril records and carries them into the bordereau extract.
The gulf1inland peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| inland ref | str | 16 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| currency code | code | 3 |

Owner: Operations team.
