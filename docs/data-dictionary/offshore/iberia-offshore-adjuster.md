# Iberia Offshore Adjuster

The nightly batch picks up open iberia offshore adjuster records and carries them into the bordereau extract.
Finance reconciles the iberia offshore adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| offshore ref | str | 12 |
| cargo class | code | 4 |
| country code | code | 2 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| status code | code | 3 |
| effective date | date | 8 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| port of loading | str | 5 |

Owner: Operations team.
