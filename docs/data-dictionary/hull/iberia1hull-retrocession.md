# Iberia1Hull Retrocession

Finance reconciles the iberia1hull retrocession totals against the ledger at the end of each period.
Every change to a iberia1hull retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| hull ref | str | 10 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| currency code | code | 3 |
| expiry date | date | 8 |
| voyage ref | str | 16 |

Owner: Underwriting team.
