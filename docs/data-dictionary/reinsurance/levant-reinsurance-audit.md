# Levant Reinsurance Audit

Finance reconciles the levant reinsurance audit totals against the ledger at the end of each period.
Every change to a levant reinsurance audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| reinsurance ref | str | 12 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| country code | code | 2 |
| created by | str | 12 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |

Owner: Finance team.
