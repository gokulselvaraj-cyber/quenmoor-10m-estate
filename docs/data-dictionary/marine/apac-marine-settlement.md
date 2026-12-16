# Apac Marine Settlement

Every change to a apac marine settlement is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac marine settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| marine ref | str | 16 |
| broker ref | str | 14 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| status code | code | 3 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
