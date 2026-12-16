# Baltic1Fleet Invoice

Underwriting authority limits apply to the baltic1fleet invoice; amounts above the limit go to a referral queue.
Every change to a baltic1fleet invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| fleet ref | str | 10 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| line count | int | 5 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| country code | code | 2 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| contact email | str | 80 |
| container count | int | 5 |

Owner: Reinsurance team.
