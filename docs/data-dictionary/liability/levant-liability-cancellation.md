# Levant Liability Cancellation

Finance reconciles the levant liability cancellation totals against the ledger at the end of each period.
The nightly batch picks up open levant liability cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| liability ref | str | 12 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| container count | int | 5 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |

Owner: Claims team.
