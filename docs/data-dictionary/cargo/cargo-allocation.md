# Cargo Allocation

The cargo allocation is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a cargo allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| cargo ref | str | 10 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| contact email | str | 80 |
| rate pct | dec | 7 |

Owner: Underwriting team.
