# Amer1Project Peril

Underwriting authority limits apply to the amer1project peril; amounts above the limit go to a referral queue.
Every change to a amer1project peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| project ref | str | 16 |
| net amount | dec | 15 |
| currency code | code | 3 |
| container count | int | 5 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| created by | str | 12 |

Owner: Finance team.
