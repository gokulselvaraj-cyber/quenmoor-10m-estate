# Apac Reinsurance Binder

Every change to a apac reinsurance binder is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac reinsurance binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| reinsurance ref | str | 16 |
| created ts | ts | 26 |
| country code | code | 2 |
| container count | int | 5 |
| port of discharge | str | 5 |
| priority | int | 3 |
| tax amount | dec | 13 |
| line count | int | 5 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Finance team.
