# Iberia1Inland Bordereau

Finance reconciles the iberia1inland bordereau totals against the ledger at the end of each period.
The nightly batch picks up open iberia1inland bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| inland ref | str | 16 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| contact email | str | 80 |
| settlement date | date | 8 |
| country code | code | 2 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| line count | int | 5 |

Owner: Underwriting team.
