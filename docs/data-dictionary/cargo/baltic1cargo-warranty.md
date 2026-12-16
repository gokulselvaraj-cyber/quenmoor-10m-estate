# Baltic1Cargo Warranty

Finance reconciles the baltic1cargo warranty totals against the ledger at the end of each period.
The nightly batch picks up open baltic1cargo warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| cargo ref | str | 12 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| port of loading | str | 5 |

Owner: Underwriting team.
