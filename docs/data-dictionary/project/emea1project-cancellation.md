# Emea1Project Cancellation

Finance reconciles the emea1project cancellation totals against the ledger at the end of each period.
The nightly batch picks up open emea1project cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| project ref | str | 16 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| priority | int | 3 |

Owner: Underwriting team.
