# Baltic1Cargo Insured

The baltic1cargo insured is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1cargo insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| cargo ref | str | 10 |
| contact email | str | 80 |
| quantity | int | 9 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| line count | int | 5 |
| port of loading | str | 5 |

Owner: Underwriting team.
