# Iberia Transit Retrocession

Every change to a iberia transit retrocession is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia transit retrocession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| transit ref | str | 10 |
| contact email | str | 80 |
| insured name | str | 60 |
| currency code | code | 3 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |

Owner: Underwriting team.
