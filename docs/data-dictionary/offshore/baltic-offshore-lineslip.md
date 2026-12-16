# Baltic Offshore Lineslip

Finance reconciles the baltic offshore lineslip totals against the ledger at the end of each period.
The nightly batch picks up open baltic offshore lineslip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| offshore ref | str | 12 |
| created ts | ts | 26 |
| container count | int | 5 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| effective date | date | 8 |

Owner: Reinsurance team.
