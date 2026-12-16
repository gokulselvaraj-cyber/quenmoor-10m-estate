# Gulf1Offshore Incident

Finance reconciles the gulf1offshore incident totals against the ledger at the end of each period.
The nightly batch picks up open gulf1offshore incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| offshore ref | str | 16 |
| line count | int | 5 |
| contact email | str | 80 |
| country code | code | 2 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |

Owner: Operations team.
