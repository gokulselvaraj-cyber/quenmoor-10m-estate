# Baltic Storage Treaty

The nightly batch picks up open baltic storage treaty records and carries them into the bordereau extract.
Finance reconciles the baltic storage treaty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| storage ref | str | 12 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| effective date | date | 8 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| container count | int | 5 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| updated ts | ts | 26 |

Owner: Claims team.
