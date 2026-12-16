# Levant2Offshore Quote

The levant2offshore quote is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant2offshore quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| offshore ref | str | 12 |
| broker ref | str | 14 |
| country code | code | 2 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| status code | code | 3 |
| remarks | str | 120 |
| approved flag | bool | 1 |

Owner: Underwriting team.
