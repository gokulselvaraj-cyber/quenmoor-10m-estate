# Emea2Reinsurance Settlement

Finance reconciles the emea2reinsurance settlement totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea2reinsurance settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| reinsurance ref | str | 12 |
| priority | int | 3 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| line count | int | 5 |
| effective date | date | 8 |
| status code | code | 3 |
| port of loading | str | 5 |

Owner: Underwriting team.
