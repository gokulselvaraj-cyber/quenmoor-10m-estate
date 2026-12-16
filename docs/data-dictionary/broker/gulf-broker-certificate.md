# Gulf Broker Certificate

Underwriting authority limits apply to the gulf broker certificate; amounts above the limit go to a referral queue.
Finance reconciles the gulf broker certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| broker ref | str | 12 |
| tax amount | dec | 13 |
| created by | str | 12 |
| status code | code | 3 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |

Owner: Operations team.
