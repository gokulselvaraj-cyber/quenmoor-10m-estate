# Iberia Storage Peril

Every change to a iberia storage peril is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia storage peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| storage ref | str | 12 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| container count | int | 5 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |

Owner: Underwriting team.
