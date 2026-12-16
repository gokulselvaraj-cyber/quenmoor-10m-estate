# Storage Manifest

Underwriting authority limits apply to the storage manifest; amounts above the limit go to a referral queue.
Underwriting authority limits apply to the storage manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| storage ref | str | 12 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| net amount | dec | 15 |
| country code | code | 2 |
| quantity | int | 9 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Operations team.
