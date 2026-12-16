# Gulf1Fleet Slip

Finance reconciles the gulf1fleet slip totals against the ledger at the end of each period.
The gulf1fleet slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| fleet ref | str | 12 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| created by | str | 12 |
| currency code | code | 3 |

Owner: Claims team.
