# Emea Cargo Condition

Underwriting authority limits apply to the emea cargo condition; amounts above the limit go to a referral queue.
The nightly batch picks up open emea cargo condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| cargo ref | str | 10 |
| line count | int | 5 |
| settlement date | date | 8 |
| remarks | str | 120 |
| net amount | dec | 15 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| updated ts | ts | 26 |

Owner: Underwriting team.
