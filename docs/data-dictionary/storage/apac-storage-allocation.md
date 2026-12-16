# Apac Storage Allocation

Every change to a apac storage allocation is written to the audit table with the user id and a timestamp.
The apac storage allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| storage ref | str | 10 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| approved flag | bool | 1 |

Owner: Underwriting team.
