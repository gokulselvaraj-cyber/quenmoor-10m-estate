# Transit Ledger

The nightly batch picks up open transit ledger records and carries them into the bordereau extract.
The transit ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| transit ref | str | 10 |
| broker ref | str | 14 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| created by | str | 12 |
| priority | int | 3 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| container count | int | 5 |

Owner: Underwriting team.
