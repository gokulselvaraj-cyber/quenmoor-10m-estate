# Emea2Reinsurance Journal

The emea2reinsurance journal is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea2reinsurance journal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| reinsurance ref | str | 16 |
| line count | int | 5 |
| effective date | date | 8 |
| port of loading | str | 5 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| created ts | ts | 26 |

Owner: Underwriting team.
