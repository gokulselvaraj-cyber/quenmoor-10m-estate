# Iberia Reinsurance Slip

Underwriting authority limits apply to the iberia reinsurance slip; amounts above the limit go to a referral queue.
Finance reconciles the iberia reinsurance slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| reinsurance ref | str | 12 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| currency code | code | 3 |
| country code | code | 2 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| vessel name | str | 40 |

Owner: Finance team.
