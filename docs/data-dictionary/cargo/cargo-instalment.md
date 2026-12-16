# Cargo Instalment

Underwriting authority limits apply to the cargo instalment; amounts above the limit go to a referral queue.
Underwriting authority limits apply to the cargo instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| cargo ref | str | 16 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| created by | str | 12 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |

Owner: Operations team.
