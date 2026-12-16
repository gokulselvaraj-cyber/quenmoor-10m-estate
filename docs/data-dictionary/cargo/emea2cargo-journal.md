# Emea2Cargo Journal

Finance reconciles the emea2cargo journal totals against the ledger at the end of each period.
The nightly batch picks up open emea2cargo journal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| cargo ref | str | 16 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| insured name | str | 60 |
| settlement date | date | 8 |
| priority | int | 3 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |

Owner: Claims team.
