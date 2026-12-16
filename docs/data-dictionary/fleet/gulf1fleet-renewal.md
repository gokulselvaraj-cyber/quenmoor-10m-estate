# Gulf1Fleet Renewal

Finance reconciles the gulf1fleet renewal totals against the ledger at the end of each period.
The nightly batch picks up open gulf1fleet renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| fleet ref | str | 10 |
| status code | code | 3 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
