# Levant Hull Allocation

Underwriting authority limits apply to the levant hull allocation; amounts above the limit go to a referral queue.
Every change to a levant hull allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| hull ref | str | 16 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| line count | int | 5 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| created by | str | 12 |
| net amount | dec | 15 |

Owner: Underwriting team.
