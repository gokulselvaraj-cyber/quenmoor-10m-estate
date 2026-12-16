# Gulf1Offshore Endorsement

The nightly batch picks up open gulf1offshore endorsement records and carries them into the bordereau extract.
Finance reconciles the gulf1offshore endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| offshore ref | str | 16 |
| broker ref | str | 14 |
| remarks | str | 120 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| peril code | code | 4 |

Owner: Claims team.
