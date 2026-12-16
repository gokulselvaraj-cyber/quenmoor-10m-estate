# Baltic1Storage Inspection

Finance reconciles the baltic1storage inspection totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic1storage inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| storage ref | str | 16 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| insured name | str | 60 |
| priority | int | 3 |

Owner: Claims team.
