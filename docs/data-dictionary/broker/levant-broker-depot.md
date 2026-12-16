# Levant Broker Depot

Underwriting authority limits apply to the levant broker depot; amounts above the limit go to a referral queue.
Every change to a levant broker depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| broker ref | str | 12 |
| effective date | date | 8 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| priority | int | 3 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
