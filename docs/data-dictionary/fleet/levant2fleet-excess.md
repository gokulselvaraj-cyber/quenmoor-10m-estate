# Levant2Fleet Excess

Every change to a levant2fleet excess is written to the audit table with the user id and a timestamp.
Every change to a levant2fleet excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| fleet ref | str | 16 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| status code | code | 3 |
| country code | code | 2 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| port of discharge | str | 5 |

Owner: Claims team.
