# Emea Inland Deductible

Underwriting authority limits apply to the emea inland deductible; amounts above the limit go to a referral queue.
Every change to a emea inland deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| inland ref | str | 10 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| effective date | date | 8 |

Owner: Claims team.
