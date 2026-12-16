# Iberia1Marine Binder

The nightly batch picks up open iberia1marine binder records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia1marine binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| marine ref | str | 16 |
| container count | int | 5 |
| settlement date | date | 8 |
| peril code | code | 4 |
| country code | code | 2 |
| lien flag | bool | 1 |
| priority | int | 3 |
| line count | int | 5 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |

Owner: Finance team.
