# Emea1Transit Condition

Every change to a emea1transit condition is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea1transit condition; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| transit ref | str | 16 |
| container count | int | 5 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| currency code | code | 3 |
| insured name | str | 60 |
| created ts | ts | 26 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |

Owner: Finance team.
