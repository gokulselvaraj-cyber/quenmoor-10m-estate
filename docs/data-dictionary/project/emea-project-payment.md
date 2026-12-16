# Emea Project Payment

Every change to a emea project payment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea project payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| project ref | str | 16 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| container count | int | 5 |
| remarks | str | 120 |
| currency code | code | 3 |

Owner: Finance team.
