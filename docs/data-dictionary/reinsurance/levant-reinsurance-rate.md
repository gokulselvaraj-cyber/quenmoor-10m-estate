# Levant Reinsurance Rate

The nightly batch picks up open levant reinsurance rate records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant reinsurance rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| reinsurance ref | str | 10 |
| created by | str | 12 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |

Owner: Operations team.
