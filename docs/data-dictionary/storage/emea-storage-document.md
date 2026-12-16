# Emea Storage Document

Every change to a emea storage document is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea storage document; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| storage ref | str | 12 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| line count | int | 5 |
| sum insured | dec | 15 |
| status code | code | 3 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| priority | int | 3 |

Owner: Reinsurance team.
