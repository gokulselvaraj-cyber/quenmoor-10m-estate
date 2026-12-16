# Amer Hull Quote

The amer hull quote is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer hull quote totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| hull ref | str | 10 |
| port of loading | str | 5 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
