# Amer Storage Inspection

The nightly batch picks up open amer storage inspection records and carries them into the bordereau extract.
Finance reconciles the amer storage inspection totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| storage ref | str | 16 |
| insured name | str | 60 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| container count | int | 5 |
| port of loading | str | 5 |

Owner: Operations team.
