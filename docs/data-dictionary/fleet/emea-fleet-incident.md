# Emea Fleet Incident

The emea fleet incident is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea fleet incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| fleet ref | str | 10 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |

Owner: Operations team.
