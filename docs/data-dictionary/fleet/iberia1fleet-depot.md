# Iberia1Fleet Depot

Every change to a iberia1fleet depot is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia1fleet depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| fleet ref | str | 16 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| remarks | str | 120 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| currency code | code | 3 |
| created by | str | 12 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
