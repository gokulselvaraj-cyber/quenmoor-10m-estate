# Baltic1Broker Policy

Underwriting authority limits apply to the baltic1broker policy; amounts above the limit go to a referral queue.
Every change to a baltic1broker policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| broker ref | str | 16 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| created ts | ts | 26 |
| insured name | str | 60 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| created by | str | 12 |
| port of loading | str | 5 |
| container count | int | 5 |

Owner: Claims team.
