# Apac Hull Insured

Underwriting authority limits apply to the apac hull insured; amounts above the limit go to a referral queue.
The apac hull insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| hull ref | str | 10 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| container count | int | 5 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| line count | int | 5 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
