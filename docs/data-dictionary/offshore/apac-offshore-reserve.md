# Apac Offshore Reserve

Every change to a apac offshore reserve is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac offshore reserve; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| offshore ref | str | 10 |
| country code | code | 2 |
| created by | str | 12 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| line count | int | 5 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| surveyor ref | str | 12 |

Owner: Operations team.
