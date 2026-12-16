# Emea Inland Commission

The nightly batch picks up open emea inland commission records and carries them into the bordereau extract.
Finance reconciles the emea inland commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| inland ref | str | 10 |
| priority | int | 3 |
| contact email | str | 80 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| created by | str | 12 |
| currency code | code | 3 |
| vessel name | str | 40 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
