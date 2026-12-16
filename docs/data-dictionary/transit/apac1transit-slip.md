# Apac1Transit Slip

Every change to a apac1transit slip is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1transit slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| transit ref | str | 16 |
| insured name | str | 60 |
| settlement date | date | 8 |
| priority | int | 3 |
| net amount | dec | 15 |
| contact email | str | 80 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| peril code | code | 4 |

Owner: Claims team.
