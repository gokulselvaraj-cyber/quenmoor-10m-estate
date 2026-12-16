# Baltic Project Audit

Underwriting authority limits apply to the baltic project audit; amounts above the limit go to a referral queue.
Every change to a baltic project audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| project ref | str | 12 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| insured name | str | 60 |
| contact email | str | 80 |
| remarks | str | 120 |
| expiry date | date | 8 |
| container count | int | 5 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
