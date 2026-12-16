# Levant2Offshore Ledger

Underwriting authority limits apply to the levant2offshore ledger; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2offshore ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| offshore ref | str | 12 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| quantity | int | 9 |
| priority | int | 3 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| line count | int | 5 |

Owner: Underwriting team.
