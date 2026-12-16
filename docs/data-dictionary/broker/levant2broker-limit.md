# Levant2Broker Limit

The levant2broker limit is created when the broker binds cover and is closed once the final settlement is posted.
The levant2broker limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| broker ref | str | 12 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| insured name | str | 60 |

Owner: Operations team.
