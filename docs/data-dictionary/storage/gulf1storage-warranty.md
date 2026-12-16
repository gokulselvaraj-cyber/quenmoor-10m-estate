# Gulf1Storage Warranty

Every change to a gulf1storage warranty is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf1storage warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| storage ref | str | 10 |
| quantity | int | 9 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Finance team.
