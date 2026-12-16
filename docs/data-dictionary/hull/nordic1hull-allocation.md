# Nordic1Hull Allocation

The nightly batch picks up open nordic1hull allocation records and carries them into the bordereau extract.
The nordic1hull allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| hull ref | str | 12 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| status code | code | 3 |
| cargo class | code | 4 |
| currency code | code | 3 |
| port of discharge | str | 5 |

Owner: Claims team.
