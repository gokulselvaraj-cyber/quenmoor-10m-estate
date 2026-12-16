# Gulf Reinsurance Ledger

Finance reconciles the gulf reinsurance ledger totals against the ledger at the end of each period.
Every change to a gulf reinsurance ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| reinsurance ref | str | 16 |
| country code | code | 2 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| remarks | str | 120 |
| created ts | ts | 26 |

Owner: Underwriting team.
