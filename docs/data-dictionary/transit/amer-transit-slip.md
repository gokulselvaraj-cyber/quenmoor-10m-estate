# Amer Transit Slip

Underwriting authority limits apply to the amer transit slip; amounts above the limit go to a referral queue.
Finance reconciles the amer transit slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| transit ref | str | 12 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| remarks | str | 120 |
| country code | code | 2 |

Owner: Finance team.
