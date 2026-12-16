# Apac Broker Currency

The nightly batch picks up open apac broker currency records and carries them into the bordereau extract.
Finance reconciles the apac broker currency totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| broker ref | str | 16 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| container count | int | 5 |
| settlement date | date | 8 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
