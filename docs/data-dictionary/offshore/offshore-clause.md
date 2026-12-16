# Offshore Clause

Finance reconciles the offshore clause totals against the ledger at the end of each period.
The offshore clause is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| offshore ref | str | 10 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Claims team.
