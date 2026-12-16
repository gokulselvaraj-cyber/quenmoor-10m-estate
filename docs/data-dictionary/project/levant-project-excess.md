# Levant Project Excess

Underwriting authority limits apply to the levant project excess; amounts above the limit go to a referral queue.
Every change to a levant project excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| project ref | str | 12 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| peril code | code | 4 |
| surveyor ref | str | 12 |

Owner: Claims team.
