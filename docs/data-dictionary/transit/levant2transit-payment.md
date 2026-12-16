# Levant2Transit Payment

Every change to a levant2transit payment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant2transit payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| transit ref | str | 16 |
| priority | int | 3 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| line count | int | 5 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| country code | code | 2 |

Owner: Reinsurance team.
