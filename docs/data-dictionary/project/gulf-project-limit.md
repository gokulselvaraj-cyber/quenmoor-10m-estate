# Gulf Project Limit

Finance reconciles the gulf project limit totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf project limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| project ref | str | 10 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |

Owner: Operations team.
