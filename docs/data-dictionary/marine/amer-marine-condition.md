# Amer Marine Condition

The amer marine condition is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer marine condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| marine ref | str | 12 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| expiry date | date | 8 |

Owner: Reinsurance team.
