# Iberia1Inland Carrier

The nightly batch picks up open iberia1inland carrier records and carries them into the bordereau extract.
Finance reconciles the iberia1inland carrier totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| inland ref | str | 10 |
| status code | code | 3 |
| container count | int | 5 |
| priority | int | 3 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| created ts | ts | 26 |

Owner: Reinsurance team.
