# Iberia1Storage Slip

Every change to a iberia1storage slip is written to the audit table with the user id and a timestamp.
Every change to a iberia1storage slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| storage ref | str | 12 |
| peril code | code | 4 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |

Owner: Claims team.
