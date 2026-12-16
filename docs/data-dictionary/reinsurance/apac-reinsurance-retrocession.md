# Apac Reinsurance Retrocession

Finance reconciles the apac reinsurance retrocession totals against the ledger at the end of each period.
Every change to a apac reinsurance retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| reinsurance ref | str | 10 |
| peril code | code | 4 |
| line count | int | 5 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| container count | int | 5 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Finance team.
