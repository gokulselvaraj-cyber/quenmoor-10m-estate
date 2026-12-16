# Gulf Fleet Depot

Underwriting authority limits apply to the gulf fleet depot; amounts above the limit go to a referral queue.
Every change to a gulf fleet depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| fleet ref | str | 10 |
| currency code | code | 3 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| container count | int | 5 |
| cargo class | code | 4 |
| status code | code | 3 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |

Owner: Claims team.
