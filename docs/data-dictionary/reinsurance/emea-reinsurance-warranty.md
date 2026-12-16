# Emea Reinsurance Warranty

Underwriting authority limits apply to the emea reinsurance warranty; amounts above the limit go to a referral queue.
Every change to a emea reinsurance warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| reinsurance ref | str | 16 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| remarks | str | 120 |

Owner: Underwriting team.
