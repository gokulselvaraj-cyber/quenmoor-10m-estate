# Gulf1Inland Carrier

The nightly batch picks up open gulf1inland carrier records and carries them into the bordereau extract.
The gulf1inland carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| inland ref | str | 10 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |

Owner: Claims team.
