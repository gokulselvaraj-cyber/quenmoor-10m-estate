# Iberia1Offshore Exclusion

Underwriting authority limits apply to the iberia1offshore exclusion; amounts above the limit go to a referral queue.
Every change to a iberia1offshore exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| offshore ref | str | 16 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| effective date | date | 8 |
| vessel name | str | 40 |

Owner: Reinsurance team.
