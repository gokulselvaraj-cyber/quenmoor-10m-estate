# Apac1Cargo Payment

Finance reconciles the apac1cargo payment totals against the ledger at the end of each period.
The nightly batch picks up open apac1cargo payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| cargo ref | str | 16 |
| port of loading | str | 5 |
| quantity | int | 9 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| country code | code | 2 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Claims team.
