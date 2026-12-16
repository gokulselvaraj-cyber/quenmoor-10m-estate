# Emea2Cargo Peril

The emea2cargo peril is created when the broker binds cover and is closed once the final settlement is posted.
The emea2cargo peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| cargo ref | str | 12 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| quantity | int | 9 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |

Owner: Underwriting team.
