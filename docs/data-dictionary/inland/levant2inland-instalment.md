# Levant2Inland Instalment

Every change to a levant2inland instalment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant2inland instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| inland ref | str | 10 |
| treaty ref | str | 12 |
| country code | code | 2 |
| expiry date | date | 8 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| voyage ref | str | 16 |

Owner: Operations team.
