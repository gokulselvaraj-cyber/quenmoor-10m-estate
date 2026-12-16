# Gulf Marine Reserve

Finance reconciles the gulf marine reserve totals against the ledger at the end of each period.
The nightly batch picks up open gulf marine reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| marine ref | str | 10 |
| created by | str | 12 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| country code | code | 2 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |

Owner: Claims team.
