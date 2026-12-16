# Iberia Transit Adjuster

Finance reconciles the iberia transit adjuster totals against the ledger at the end of each period.
The iberia transit adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| transit ref | str | 16 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| line count | int | 5 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| peril code | code | 4 |
| contact email | str | 80 |
| priority | int | 3 |
| cancelled flag | bool | 1 |

Owner: Operations team.
