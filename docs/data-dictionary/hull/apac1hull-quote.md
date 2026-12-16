# Apac1Hull Quote

Finance reconciles the apac1hull quote totals against the ledger at the end of each period.
The nightly batch picks up open apac1hull quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| hull ref | str | 16 |
| effective date | date | 8 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| status code | code | 3 |

Owner: Operations team.
