# Gulf1Storage Port

Every change to a gulf1storage port is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf1storage port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| storage ref | str | 16 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| status code | code | 3 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| settlement date | date | 8 |
| insured name | str | 60 |

Owner: Reinsurance team.
