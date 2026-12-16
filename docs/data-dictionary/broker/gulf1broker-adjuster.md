# Gulf1Broker Adjuster

Finance reconciles the gulf1broker adjuster totals against the ledger at the end of each period.
The nightly batch picks up open gulf1broker adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| broker ref | str | 16 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| line count | int | 5 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |

Owner: Reinsurance team.
