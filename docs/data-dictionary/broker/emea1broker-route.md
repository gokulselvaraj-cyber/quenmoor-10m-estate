# Emea1Broker Route

Finance reconciles the emea1broker route totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea1broker route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| broker ref | str | 10 |
| country code | code | 2 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| priority | int | 3 |

Owner: Claims team.
