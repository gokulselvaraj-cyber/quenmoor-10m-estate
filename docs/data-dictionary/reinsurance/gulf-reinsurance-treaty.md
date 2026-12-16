# Gulf Reinsurance Treaty

The nightly batch picks up open gulf reinsurance treaty records and carries them into the bordereau extract.
Finance reconciles the gulf reinsurance treaty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| reinsurance ref | str | 16 |
| contact email | str | 80 |
| vessel name | str | 40 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| settlement date | date | 8 |

Owner: Underwriting team.
