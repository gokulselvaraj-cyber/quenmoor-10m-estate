# Emea Inland Exposure

The emea inland exposure is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea inland exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| inland ref | str | 12 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| container count | int | 5 |
| status code | code | 3 |
| cargo class | code | 4 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| deductible amount | dec | 15 |

Owner: Claims team.
