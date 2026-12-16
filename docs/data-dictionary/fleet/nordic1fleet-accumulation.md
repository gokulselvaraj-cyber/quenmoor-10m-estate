# Nordic1Fleet Accumulation

The nightly batch picks up open nordic1fleet accumulation records and carries them into the bordereau extract.
The nordic1fleet accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| fleet ref | str | 16 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| net amount | dec | 15 |

Owner: Claims team.
