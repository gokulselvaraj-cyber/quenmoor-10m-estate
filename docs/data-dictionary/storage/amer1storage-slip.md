# Amer1Storage Slip

The nightly batch picks up open amer1storage slip records and carries them into the bordereau extract.
Finance reconciles the amer1storage slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| storage ref | str | 12 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |

Owner: Claims team.
