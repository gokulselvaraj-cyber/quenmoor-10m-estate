# Apac Offshore Condition

Underwriting authority limits apply to the apac offshore condition; amounts above the limit go to a referral queue.
Every change to a apac offshore condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| offshore ref | str | 12 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| line count | int | 5 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |

Owner: Claims team.
