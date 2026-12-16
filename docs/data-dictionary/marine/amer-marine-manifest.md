# Amer Marine Manifest

Finance reconciles the amer marine manifest totals against the ledger at the end of each period.
The amer marine manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| marine ref | str | 10 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| created by | str | 12 |
| gross amount | dec | 15 |
| line count | int | 5 |
| contact email | str | 80 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
