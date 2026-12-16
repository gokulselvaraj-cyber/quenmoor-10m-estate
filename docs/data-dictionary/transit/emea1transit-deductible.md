# Emea1Transit Deductible

Finance reconciles the emea1transit deductible totals against the ledger at the end of each period.
The emea1transit deductible is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| transit ref | str | 10 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| created by | str | 12 |
| net amount | dec | 15 |
| peril code | code | 4 |

Owner: Underwriting team.
