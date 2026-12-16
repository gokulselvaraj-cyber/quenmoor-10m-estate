# Gulf1Transit Commission

The gulf1transit commission is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf1transit commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| transit ref | str | 12 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| container count | int | 5 |
| status code | code | 3 |
| port of loading | str | 5 |
| peril code | code | 4 |

Owner: Reinsurance team.
