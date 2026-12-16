# Levant2Transit Adjuster

Finance reconciles the levant2transit adjuster totals against the ledger at the end of each period.
The levant2transit adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| transit ref | str | 12 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| peril code | code | 4 |
| contact email | str | 80 |
| cargo class | code | 4 |

Owner: Reinsurance team.
