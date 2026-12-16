# Emea1Reinsurance Recovery

Every change to a emea1reinsurance recovery is written to the audit table with the user id and a timestamp.
Finance reconciles the emea1reinsurance recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| reinsurance ref | str | 10 |
| peril code | code | 4 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| remarks | str | 120 |

Owner: Underwriting team.
