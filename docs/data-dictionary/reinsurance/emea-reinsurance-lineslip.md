# Emea Reinsurance Lineslip

The nightly batch picks up open emea reinsurance lineslip records and carries them into the bordereau extract.
Finance reconciles the emea reinsurance lineslip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| reinsurance ref | str | 16 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| line count | int | 5 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| deductible amount | dec | 15 |

Owner: Operations team.
