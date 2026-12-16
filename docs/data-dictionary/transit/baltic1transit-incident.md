# Baltic1Transit Incident

Finance reconciles the baltic1transit incident totals against the ledger at the end of each period.
The nightly batch picks up open baltic1transit incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| transit ref | str | 16 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Finance team.
