# Reinsurance Limit

Every change to a reinsurance limit is written to the audit table with the user id and a timestamp.
Finance reconciles the reinsurance limit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| reinsurance ref | str | 10 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| effective date | date | 8 |
| peril code | code | 4 |

Owner: Underwriting team.
