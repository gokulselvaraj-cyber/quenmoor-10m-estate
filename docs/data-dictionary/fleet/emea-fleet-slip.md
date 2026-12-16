# Emea Fleet Slip

Finance reconciles the emea fleet slip totals against the ledger at the end of each period.
The emea fleet slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| fleet ref | str | 16 |
| created by | str | 12 |
| country code | code | 2 |
| status code | code | 3 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |

Owner: Underwriting team.
