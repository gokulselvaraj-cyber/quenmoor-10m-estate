# Nordic1Fleet Manifest

The nordic1fleet manifest is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1fleet manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| fleet ref | str | 12 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| contact email | str | 80 |
| net amount | dec | 15 |
| created by | str | 12 |
| effective date | date | 8 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| port of loading | str | 5 |

Owner: Underwriting team.
