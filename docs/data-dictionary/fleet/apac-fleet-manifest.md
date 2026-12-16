# Apac Fleet Manifest

Underwriting authority limits apply to the apac fleet manifest; amounts above the limit go to a referral queue.
The apac fleet manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| fleet ref | str | 16 |
| created ts | ts | 26 |
| priority | int | 3 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| created by | str | 12 |
| contact email | str | 80 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| rate pct | dec | 7 |

Owner: Underwriting team.
