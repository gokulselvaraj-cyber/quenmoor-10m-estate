# Gulf Fleet Vessel

The gulf fleet vessel is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf fleet vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| fleet ref | str | 16 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| contact email | str | 80 |
| country code | code | 2 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
