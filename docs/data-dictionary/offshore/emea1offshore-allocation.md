# Emea1Offshore Allocation

Underwriting authority limits apply to the emea1offshore allocation; amounts above the limit go to a referral queue.
The emea1offshore allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| offshore ref | str | 16 |
| rate pct | dec | 7 |
| status code | code | 3 |
| peril code | code | 4 |
| remarks | str | 120 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| contact email | str | 80 |
| created by | str | 12 |
| approved flag | bool | 1 |
| line count | int | 5 |

Owner: Operations team.
