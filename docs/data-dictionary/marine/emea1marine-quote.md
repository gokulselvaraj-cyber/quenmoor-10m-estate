# Emea1Marine Quote

Finance reconciles the emea1marine quote totals against the ledger at the end of each period.
The nightly batch picks up open emea1marine quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| marine ref | str | 16 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| country code | code | 2 |
| voyage ref | str | 16 |
| created by | str | 12 |
| effective date | date | 8 |
| line count | int | 5 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| currency code | code | 3 |

Owner: Operations team.
