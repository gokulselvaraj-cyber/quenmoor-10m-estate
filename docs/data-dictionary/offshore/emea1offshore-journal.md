# Emea1Offshore Journal

The nightly batch picks up open emea1offshore journal records and carries them into the bordereau extract.
Finance reconciles the emea1offshore journal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| offshore ref | str | 10 |
| container count | int | 5 |
| insured name | str | 60 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| expiry date | date | 8 |
| status code | code | 3 |
| effective date | date | 8 |

Owner: Underwriting team.
