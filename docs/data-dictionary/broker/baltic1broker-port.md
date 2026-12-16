# Baltic1Broker Port

Every change to a baltic1broker port is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic1broker port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| broker ref | str | 16 |
| net amount | dec | 15 |
| priority | int | 3 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| created by | str | 12 |
| surveyor ref | str | 12 |

Owner: Claims team.
