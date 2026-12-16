# Amer1Fleet Excess

Finance reconciles the amer1fleet excess totals against the ledger at the end of each period.
The nightly batch picks up open amer1fleet excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| fleet ref | str | 10 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| country code | code | 2 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| updated ts | ts | 26 |
| vessel name | str | 40 |

Owner: Operations team.
