# Baltic1Cargo Coverage

Underwriting authority limits apply to the baltic1cargo coverage; amounts above the limit go to a referral queue.
Every change to a baltic1cargo coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| cargo ref | str | 12 |
| peril code | code | 4 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| quantity | int | 9 |
| currency code | code | 3 |
| contact email | str | 80 |
| vessel name | str | 40 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| container count | int | 5 |

Owner: Reinsurance team.
