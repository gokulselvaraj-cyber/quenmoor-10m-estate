# Apac1Storage Inspection

Finance reconciles the apac1storage inspection totals against the ledger at the end of each period.
The nightly batch picks up open apac1storage inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| storage ref | str | 12 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |

Owner: Claims team.
