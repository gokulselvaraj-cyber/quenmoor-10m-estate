# Apac1Inland Exclusion

Finance reconciles the apac1inland exclusion totals against the ledger at the end of each period.
The apac1inland exclusion is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| inland ref | str | 16 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| remarks | str | 120 |

Owner: Reinsurance team.
