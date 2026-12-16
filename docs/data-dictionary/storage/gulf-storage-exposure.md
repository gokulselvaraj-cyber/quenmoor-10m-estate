# Gulf Storage Exposure

Every change to a gulf storage exposure is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf storage exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| storage ref | str | 16 |
| quantity | int | 9 |
| effective date | date | 8 |
| broker ref | str | 14 |
| country code | code | 2 |
| created by | str | 12 |
| voyage ref | str | 16 |
| line count | int | 5 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| insured name | str | 60 |

Owner: Operations team.
