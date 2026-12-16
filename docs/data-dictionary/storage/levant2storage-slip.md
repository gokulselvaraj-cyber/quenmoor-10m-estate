# Levant2Storage Slip

The nightly batch picks up open levant2storage slip records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2storage slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| storage ref | str | 12 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| country code | code | 2 |
| broker ref | str | 14 |
| priority | int | 3 |
| approved flag | bool | 1 |
| net amount | dec | 15 |

Owner: Operations team.
