# Apac Project Port

Underwriting authority limits apply to the apac project port; amounts above the limit go to a referral queue.
The apac project port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| project ref | str | 12 |
| line count | int | 5 |
| container count | int | 5 |
| port of discharge | str | 5 |
| priority | int | 3 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| created by | str | 12 |
| broker ref | str | 14 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
