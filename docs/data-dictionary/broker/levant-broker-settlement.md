# Levant Broker Settlement

The nightly batch picks up open levant broker settlement records and carries them into the bordereau extract.
The levant broker settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| broker ref | str | 10 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| port of loading | str | 5 |

Owner: Claims team.
