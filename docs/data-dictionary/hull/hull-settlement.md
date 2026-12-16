# Hull Settlement

The nightly batch picks up open hull settlement records and carries them into the bordereau extract.
The hull settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| hull ref | str | 12 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| created ts | ts | 26 |
| created by | str | 12 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| lien flag | bool | 1 |

Owner: Underwriting team.
