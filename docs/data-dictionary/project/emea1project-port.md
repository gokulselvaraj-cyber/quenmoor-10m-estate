# Emea1Project Port

The emea1project port is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea1project port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| project ref | str | 10 |
| effective date | date | 8 |
| created by | str | 12 |
| currency code | code | 3 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| line count | int | 5 |
| container count | int | 5 |
| broker ref | str | 14 |
| insured name | str | 60 |
| contact email | str | 80 |

Owner: Operations team.
