# Levant Hull Journal

Every change to a levant hull journal is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant hull journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| hull ref | str | 10 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| effective date | date | 8 |

Owner: Reinsurance team.
