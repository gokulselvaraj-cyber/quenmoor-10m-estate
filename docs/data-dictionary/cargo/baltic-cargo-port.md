# Baltic Cargo Port

Finance reconciles the baltic cargo port totals against the ledger at the end of each period.
The nightly batch picks up open baltic cargo port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| cargo ref | str | 16 |
| status code | code | 3 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| country code | code | 2 |
| port of discharge | str | 5 |
| broker ref | str | 14 |

Owner: Reinsurance team.
