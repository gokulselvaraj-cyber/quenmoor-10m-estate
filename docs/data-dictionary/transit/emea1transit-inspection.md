# Emea1Transit Inspection

The emea1transit inspection is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea1transit inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| transit ref | str | 10 |
| vessel name | str | 40 |
| container count | int | 5 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| effective date | date | 8 |
| port of loading | str | 5 |
| line count | int | 5 |
| country code | code | 2 |
| peril code | code | 4 |
| quantity | int | 9 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
