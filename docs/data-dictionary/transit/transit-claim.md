# Transit Claim

Finance reconciles the transit claim totals against the ledger at the end of each period.
The nightly batch picks up open transit claim records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| transit ref | str | 12 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| sum insured | dec | 15 |

Owner: Claims team.
