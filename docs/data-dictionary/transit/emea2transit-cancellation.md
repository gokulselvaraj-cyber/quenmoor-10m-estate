# Emea2Transit Cancellation

Every change to a emea2transit cancellation is written to the audit table with the user id and a timestamp.
Finance reconciles the emea2transit cancellation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| transit ref | str | 10 |
| port of loading | str | 5 |
| line count | int | 5 |
| remarks | str | 120 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| expiry date | date | 8 |

Owner: Underwriting team.
