# Amer Reinsurance Inspection

The nightly batch picks up open amer reinsurance inspection records and carries them into the bordereau extract.
Finance reconciles the amer reinsurance inspection totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| reinsurance ref | str | 10 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| contact email | str | 80 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| created by | str | 12 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| country code | code | 2 |

Owner: Operations team.
