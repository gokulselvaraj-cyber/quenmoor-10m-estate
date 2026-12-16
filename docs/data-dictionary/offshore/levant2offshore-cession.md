# Levant2Offshore Cession

Every change to a levant2offshore cession is written to the audit table with the user id and a timestamp.
Every change to a levant2offshore cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| offshore ref | str | 10 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| created ts | ts | 26 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
