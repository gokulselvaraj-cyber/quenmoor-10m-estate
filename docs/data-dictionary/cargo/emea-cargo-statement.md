# Emea Cargo Statement

The nightly batch picks up open emea cargo statement records and carries them into the bordereau extract.
Finance reconciles the emea cargo statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| cargo ref | str | 16 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |

Owner: Operations team.
