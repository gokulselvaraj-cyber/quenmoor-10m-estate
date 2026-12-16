# Baltic1Transit Treaty

Finance reconciles the baltic1transit treaty totals against the ledger at the end of each period.
The nightly batch picks up open baltic1transit treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| transit ref | str | 16 |
| peril code | code | 4 |
| created by | str | 12 |
| country code | code | 2 |
| container count | int | 5 |
| insured name | str | 60 |
| port of loading | str | 5 |
| broker ref | str | 14 |

Owner: Reinsurance team.
