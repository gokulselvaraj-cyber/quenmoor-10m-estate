# Emea Hull Certificate

The emea hull certificate is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea hull certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| hull ref | str | 12 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| status code | code | 3 |
| country code | code | 2 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| expiry date | date | 8 |

Owner: Reinsurance team.
