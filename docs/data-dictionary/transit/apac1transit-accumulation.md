# Apac1Transit Accumulation

The apac1transit accumulation is created when the broker binds cover and is closed once the final settlement is posted.
The apac1transit accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| transit ref | str | 10 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
