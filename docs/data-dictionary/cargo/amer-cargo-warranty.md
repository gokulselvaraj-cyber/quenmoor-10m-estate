# Amer Cargo Warranty

Finance reconciles the amer cargo warranty totals against the ledger at the end of each period.
The nightly batch picks up open amer cargo warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| cargo ref | str | 10 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| vessel name | str | 40 |

Owner: Reinsurance team.
