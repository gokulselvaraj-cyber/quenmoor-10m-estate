# Levant Inland Settlement

The nightly batch picks up open levant inland settlement records and carries them into the bordereau extract.
Finance reconciles the levant inland settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| inland ref | str | 12 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| broker ref | str | 14 |
| created by | str | 12 |
| quantity | int | 9 |
| remarks | str | 120 |
| contact email | str | 80 |

Owner: Reinsurance team.
