# Baltic1Inland Deductible

The baltic1inland deductible is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic1inland deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| inland ref | str | 16 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
