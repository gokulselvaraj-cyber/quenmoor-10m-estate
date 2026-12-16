# Baltic1Transit Voyage

The nightly batch picks up open baltic1transit voyage records and carries them into the bordereau extract.
Finance reconciles the baltic1transit voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| transit ref | str | 12 |
| contact email | str | 80 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| status code | code | 3 |

Owner: Underwriting team.
