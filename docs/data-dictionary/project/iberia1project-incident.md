# Iberia1Project Incident

Finance reconciles the iberia1project incident totals against the ledger at the end of each period.
The nightly batch picks up open iberia1project incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| project ref | str | 10 |
| expiry date | date | 8 |
| country code | code | 2 |
| currency code | code | 3 |
| container count | int | 5 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |

Owner: Claims team.
