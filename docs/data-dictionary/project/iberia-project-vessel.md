# Iberia Project Vessel

The nightly batch picks up open iberia project vessel records and carries them into the bordereau extract.
Finance reconciles the iberia project vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| project ref | str | 16 |
| country code | code | 2 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
