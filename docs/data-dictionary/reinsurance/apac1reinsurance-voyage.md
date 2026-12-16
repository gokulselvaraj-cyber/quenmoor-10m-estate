# Apac1Reinsurance Voyage

The nightly batch picks up open apac1reinsurance voyage records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac1reinsurance voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| reinsurance ref | str | 12 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| expiry date | date | 8 |

Owner: Reinsurance team.
