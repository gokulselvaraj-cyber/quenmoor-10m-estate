# Apac Marine Manifest

Underwriting authority limits apply to the apac marine manifest; amounts above the limit go to a referral queue.
Finance reconciles the apac marine manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| marine ref | str | 16 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| country code | code | 2 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |

Owner: Operations team.
