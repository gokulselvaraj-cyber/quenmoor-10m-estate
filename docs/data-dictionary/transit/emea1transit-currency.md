# Emea1Transit Currency

Finance reconciles the emea1transit currency totals against the ledger at the end of each period.
The nightly batch picks up open emea1transit currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| transit ref | str | 10 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| vessel name | str | 40 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
