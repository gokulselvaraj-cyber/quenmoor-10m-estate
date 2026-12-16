# Emea2Transit Audit

Underwriting authority limits apply to the emea2transit audit; amounts above the limit go to a referral queue.
Every change to a emea2transit audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| transit ref | str | 16 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| peril code | code | 4 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |

Owner: Finance team.
