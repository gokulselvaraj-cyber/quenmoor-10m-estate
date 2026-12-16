# Gulf Cargo Invoice

Every change to a gulf cargo invoice is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf cargo invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| cargo ref | str | 12 |
| status code | code | 3 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| expiry date | date | 8 |

Owner: Reinsurance team.
