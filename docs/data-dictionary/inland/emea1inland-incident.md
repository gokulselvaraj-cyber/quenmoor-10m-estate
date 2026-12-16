# Emea1Inland Incident

Every change to a emea1inland incident is written to the audit table with the user id and a timestamp.
Finance reconciles the emea1inland incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| inland ref | str | 10 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| gross amount | dec | 15 |

Owner: Claims team.
