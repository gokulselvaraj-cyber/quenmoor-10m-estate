# Apac Storage Incident

Finance reconciles the apac storage incident totals against the ledger at the end of each period.
Every change to a apac storage incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| storage ref | str | 10 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| net amount | dec | 15 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| insured name | str | 60 |

Owner: Underwriting team.
