# Nordic Transit Policy

Finance reconciles the nordic transit policy totals against the ledger at the end of each period.
The nightly batch picks up open nordic transit policy records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| transit ref | str | 12 |
| broker ref | str | 14 |
| contact email | str | 80 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| insured name | str | 60 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| line count | int | 5 |

Owner: Reinsurance team.
