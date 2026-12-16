# Apac1Transit Insured

Finance reconciles the apac1transit insured totals against the ledger at the end of each period.
The nightly batch picks up open apac1transit insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| transit ref | str | 10 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| remarks | str | 120 |
| quantity | int | 9 |
| priority | int | 3 |
| sum insured | dec | 15 |
| effective date | date | 8 |

Owner: Reinsurance team.
