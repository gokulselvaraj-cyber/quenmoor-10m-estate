# Nordic Project Document

The nordic project document is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic project document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| project ref | str | 16 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| remarks | str | 120 |

Owner: Operations team.
