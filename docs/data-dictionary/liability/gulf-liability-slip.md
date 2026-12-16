# Gulf Liability Slip

Underwriting authority limits apply to the gulf liability slip; amounts above the limit go to a referral queue.
Every change to a gulf liability slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| liability ref | str | 16 |
| broker ref | str | 14 |
| container count | int | 5 |
| sum insured | dec | 15 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| currency code | code | 3 |

Owner: Reinsurance team.
