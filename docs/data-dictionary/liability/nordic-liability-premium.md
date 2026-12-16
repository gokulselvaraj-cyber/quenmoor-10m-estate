# Nordic Liability Premium

Every change to a nordic liability premium is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic liability premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| liability ref | str | 16 |
| priority | int | 3 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| expiry date | date | 8 |
| insured name | str | 60 |
| country code | code | 2 |
| effective date | date | 8 |

Owner: Finance team.
