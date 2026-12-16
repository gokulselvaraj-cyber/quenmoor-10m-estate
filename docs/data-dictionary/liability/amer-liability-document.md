# Amer Liability Document

Every change to a amer liability document is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer liability document; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| liability ref | str | 12 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| container count | int | 5 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| country code | code | 2 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |

Owner: Finance team.
