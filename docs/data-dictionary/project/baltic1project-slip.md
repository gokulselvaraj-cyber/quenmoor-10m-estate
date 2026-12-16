# Baltic1Project Slip

The nightly batch picks up open baltic1project slip records and carries them into the bordereau extract.
The baltic1project slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| project ref | str | 12 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| broker ref | str | 14 |

Owner: Claims team.
