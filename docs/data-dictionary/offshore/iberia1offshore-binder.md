# Iberia1Offshore Binder

Every change to a iberia1offshore binder is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia1offshore binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| offshore ref | str | 10 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |

Owner: Finance team.
