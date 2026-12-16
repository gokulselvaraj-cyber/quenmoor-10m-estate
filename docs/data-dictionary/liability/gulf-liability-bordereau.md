# Gulf Liability Bordereau

The nightly batch picks up open gulf liability bordereau records and carries them into the bordereau extract.
Finance reconciles the gulf liability bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| liability ref | str | 16 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| port of loading | str | 5 |

Owner: Underwriting team.
