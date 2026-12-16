# Nordic Marine Currency

The nightly batch picks up open nordic marine currency records and carries them into the bordereau extract.
The nordic marine currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| marine ref | str | 10 |
| remarks | str | 120 |
| quantity | int | 9 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| net amount | dec | 15 |
| line count | int | 5 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
