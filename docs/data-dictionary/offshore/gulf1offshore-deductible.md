# Gulf1Offshore Deductible

Underwriting authority limits apply to the gulf1offshore deductible; amounts above the limit go to a referral queue.
Every change to a gulf1offshore deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| offshore ref | str | 10 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| broker ref | str | 14 |

Owner: Operations team.
