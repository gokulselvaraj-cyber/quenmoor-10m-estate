# Gulf1Offshore Port

Underwriting authority limits apply to the gulf1offshore port; amounts above the limit go to a referral queue.
The gulf1offshore port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| offshore ref | str | 10 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| line count | int | 5 |

Owner: Underwriting team.
