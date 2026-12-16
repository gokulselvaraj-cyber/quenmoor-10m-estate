# Apac1Hull Audit

Every change to a apac1hull audit is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1hull audit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| hull ref | str | 10 |
| container count | int | 5 |
| quantity | int | 9 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| country code | code | 2 |
| settlement date | date | 8 |
| port of discharge | str | 5 |

Owner: Underwriting team.
