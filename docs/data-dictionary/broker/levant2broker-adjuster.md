# Levant2Broker Adjuster

Underwriting authority limits apply to the levant2broker adjuster; amounts above the limit go to a referral queue.
The levant2broker adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| broker ref | str | 10 |
| contact email | str | 80 |
| country code | code | 2 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| remarks | str | 120 |
| cargo class | code | 4 |
| priority | int | 3 |
| effective date | date | 8 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
