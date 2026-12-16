# Gulf1Broker Voyage

Underwriting authority limits apply to the gulf1broker voyage; amounts above the limit go to a referral queue.
Every change to a gulf1broker voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| broker ref | str | 12 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| country code | code | 2 |
| priority | int | 3 |
| port of discharge | str | 5 |

Owner: Claims team.
