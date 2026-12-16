# Gulf1Transit Vessel

The nightly batch picks up open gulf1transit vessel records and carries them into the bordereau extract.
Finance reconciles the gulf1transit vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| transit ref | str | 12 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| quantity | int | 9 |

Owner: Underwriting team.
