# Gulf1Project Adjuster

The nightly batch picks up open gulf1project adjuster records and carries them into the bordereau extract.
Finance reconciles the gulf1project adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| project ref | str | 10 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| line count | int | 5 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
