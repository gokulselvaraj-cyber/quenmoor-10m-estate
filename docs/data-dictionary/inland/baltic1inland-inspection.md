# Baltic1Inland Inspection

The nightly batch picks up open baltic1inland inspection records and carries them into the bordereau extract.
The baltic1inland inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| inland ref | str | 12 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| country code | code | 2 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| created by | str | 12 |
| created ts | ts | 26 |
| peril code | code | 4 |
| deductible amount | dec | 15 |

Owner: Operations team.
