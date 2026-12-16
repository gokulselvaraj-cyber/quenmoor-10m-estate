# Cargo Salvage

Underwriting authority limits apply to the cargo salvage; amounts above the limit go to a referral queue.
Underwriting authority limits apply to the cargo salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| cargo ref | str | 12 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| priority | int | 3 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| cargo class | code | 4 |

Owner: Operations team.
