# Baltic1Transit Bordereau

Underwriting authority limits apply to the baltic1transit bordereau; amounts above the limit go to a referral queue.
Every change to a baltic1transit bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| transit ref | str | 10 |
| tax amount | dec | 13 |
| priority | int | 3 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| net amount | dec | 15 |

Owner: Finance team.
