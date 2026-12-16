# Gulf1Transit Container

The nightly batch picks up open gulf1transit container records and carries them into the bordereau extract.
Finance reconciles the gulf1transit container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| transit ref | str | 12 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| remarks | str | 120 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| contact email | str | 80 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
