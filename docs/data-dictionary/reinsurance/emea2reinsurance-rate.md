# Emea2Reinsurance Rate

Finance reconciles the emea2reinsurance rate totals against the ledger at the end of each period.
Every change to a emea2reinsurance rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| reinsurance ref | str | 16 |
| currency code | code | 3 |
| quantity | int | 9 |
| status code | code | 3 |
| created by | str | 12 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| container count | int | 5 |
| priority | int | 3 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
