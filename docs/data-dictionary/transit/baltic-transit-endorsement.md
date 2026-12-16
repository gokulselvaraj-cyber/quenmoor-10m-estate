# Baltic Transit Endorsement

The baltic transit endorsement is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic transit endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| transit ref | str | 10 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| contact email | str | 80 |
| vessel name | str | 40 |
| quantity | int | 9 |

Owner: Reinsurance team.
