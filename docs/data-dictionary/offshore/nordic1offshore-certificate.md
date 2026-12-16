# Nordic1Offshore Certificate

The nightly batch picks up open nordic1offshore certificate records and carries them into the bordereau extract.
Finance reconciles the nordic1offshore certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| offshore ref | str | 12 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
