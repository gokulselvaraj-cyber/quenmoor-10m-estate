# Emea Fleet Inspection

Underwriting authority limits apply to the emea fleet inspection; amounts above the limit go to a referral queue.
Finance reconciles the emea fleet inspection totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| fleet ref | str | 10 |
| peril code | code | 4 |
| priority | int | 3 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |

Owner: Operations team.
