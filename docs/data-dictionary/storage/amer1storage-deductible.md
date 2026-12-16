# Amer1Storage Deductible

Every change to a amer1storage deductible is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1storage deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| storage ref | str | 12 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| effective date | date | 8 |
| priority | int | 3 |
| country code | code | 2 |

Owner: Reinsurance team.
