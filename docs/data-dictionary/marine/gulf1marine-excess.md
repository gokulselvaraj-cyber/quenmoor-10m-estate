# Gulf1Marine Excess

Underwriting authority limits apply to the gulf1marine excess; amounts above the limit go to a referral queue.
Finance reconciles the gulf1marine excess totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| marine ref | str | 10 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
