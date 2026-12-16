# Emea1Marine Depot

Underwriting authority limits apply to the emea1marine depot; amounts above the limit go to a referral queue.
Finance reconciles the emea1marine depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| marine ref | str | 16 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |

Owner: Operations team.
