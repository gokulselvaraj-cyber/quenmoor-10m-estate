# Emea Cargo Instalment

Every change to a emea cargo instalment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea cargo instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| cargo ref | str | 10 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| line count | int | 5 |
| container count | int | 5 |
| priority | int | 3 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
