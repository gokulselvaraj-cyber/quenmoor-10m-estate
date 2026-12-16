# Baltic1Liability Settlement

Every change to a baltic1liability settlement is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1liability settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| liability ref | str | 12 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| created by | str | 12 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |

Owner: Underwriting team.
