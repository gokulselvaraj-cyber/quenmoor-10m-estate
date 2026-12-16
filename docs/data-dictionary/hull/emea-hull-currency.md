# Emea Hull Currency

Every change to a emea hull currency is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea hull currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| hull ref | str | 12 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| effective date | date | 8 |
| container count | int | 5 |

Owner: Operations team.
