# Gulf Fleet Exposure

Every change to a gulf fleet exposure is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf fleet exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| fleet ref | str | 12 |
| created by | str | 12 |
| remarks | str | 120 |
| country code | code | 2 |
| treaty ref | str | 12 |
| line count | int | 5 |
| port of discharge | str | 5 |
| container count | int | 5 |
| insured name | str | 60 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |

Owner: Finance team.
