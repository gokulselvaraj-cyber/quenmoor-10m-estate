# Iberia1Reinsurance Binder

Underwriting authority limits apply to the iberia1reinsurance binder; amounts above the limit go to a referral queue.
Finance reconciles the iberia1reinsurance binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| reinsurance ref | str | 10 |
| effective date | date | 8 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| quantity | int | 9 |

Owner: Underwriting team.
