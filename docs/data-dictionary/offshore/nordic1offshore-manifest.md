# Nordic1Offshore Manifest

Underwriting authority limits apply to the nordic1offshore manifest; amounts above the limit go to a referral queue.
Every change to a nordic1offshore manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| offshore ref | str | 10 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| quantity | int | 9 |
| status code | code | 3 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| insured name | str | 60 |

Owner: Claims team.
