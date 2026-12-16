# Amer Offshore Journal

The amer offshore journal is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer offshore journal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| offshore ref | str | 12 |
| port of loading | str | 5 |
| country code | code | 2 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| priority | int | 3 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Finance team.
