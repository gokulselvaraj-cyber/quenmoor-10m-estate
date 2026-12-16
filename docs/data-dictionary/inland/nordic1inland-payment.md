# Nordic1Inland Payment

The nightly batch picks up open nordic1inland payment records and carries them into the bordereau extract.
Finance reconciles the nordic1inland payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| inland ref | str | 12 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| status code | code | 3 |
| contact email | str | 80 |
| priority | int | 3 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| effective date | date | 8 |

Owner: Finance team.
