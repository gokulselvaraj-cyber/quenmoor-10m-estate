# Transit Invoice

Underwriting authority limits apply to the transit invoice; amounts above the limit go to a referral queue.
The transit invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| transit ref | str | 12 |
| quantity | int | 9 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| approved flag | bool | 1 |

Owner: Operations team.
