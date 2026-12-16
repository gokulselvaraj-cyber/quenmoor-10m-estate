# Emea1Transit Binder

Finance reconciles the emea1transit binder totals against the ledger at the end of each period.
The emea1transit binder is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| transit ref | str | 10 |
| settlement date | date | 8 |
| insured name | str | 60 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| remarks | str | 120 |
| created by | str | 12 |

Owner: Underwriting team.
