# Gulf Fleet Settlement

Every change to a gulf fleet settlement is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf fleet settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| fleet ref | str | 16 |
| line count | int | 5 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| port of loading | str | 5 |
| effective date | date | 8 |

Owner: Claims team.
