# Apac1Liability Certificate

Finance reconciles the apac1liability certificate totals against the ledger at the end of each period.
The nightly batch picks up open apac1liability certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| liability ref | str | 16 |
| country code | code | 2 |
| currency code | code | 3 |
| container count | int | 5 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| line count | int | 5 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| created ts | ts | 26 |

Owner: Claims team.
