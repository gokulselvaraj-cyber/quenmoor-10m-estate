# Nordic Liability Peril

Every change to a nordic liability peril is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic liability peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| liability ref | str | 12 |
| status code | code | 3 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| container count | int | 5 |
| contact email | str | 80 |
| currency code | code | 3 |
| created by | str | 12 |
| country code | code | 2 |

Owner: Finance team.
