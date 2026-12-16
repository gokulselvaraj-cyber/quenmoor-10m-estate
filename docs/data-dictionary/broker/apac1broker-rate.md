# Apac1Broker Rate

The nightly batch picks up open apac1broker rate records and carries them into the bordereau extract.
Finance reconciles the apac1broker rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| broker ref | str | 16 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| line count | int | 5 |
| currency code | code | 3 |

Owner: Reinsurance team.
