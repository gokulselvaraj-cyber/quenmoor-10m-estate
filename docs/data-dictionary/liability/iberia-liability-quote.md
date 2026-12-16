# Iberia Liability Quote

The iberia liability quote is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia liability quote totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| liability ref | str | 16 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| cargo class | code | 4 |
| country code | code | 2 |
| priority | int | 3 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| status code | code | 3 |

Owner: Underwriting team.
