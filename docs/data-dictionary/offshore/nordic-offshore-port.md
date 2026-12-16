# Nordic Offshore Port

Underwriting authority limits apply to the nordic offshore port; amounts above the limit go to a referral queue.
Every change to a nordic offshore port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| offshore ref | str | 10 |
| peril code | code | 4 |
| effective date | date | 8 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
