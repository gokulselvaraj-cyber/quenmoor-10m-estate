# Gulf1Hull Surveyor

The nightly batch picks up open gulf1hull surveyor records and carries them into the bordereau extract.
Finance reconciles the gulf1hull surveyor totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| hull ref | str | 16 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| created by | str | 12 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
