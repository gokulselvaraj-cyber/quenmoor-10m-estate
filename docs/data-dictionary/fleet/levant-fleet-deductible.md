# Levant Fleet Deductible

Underwriting authority limits apply to the levant fleet deductible; amounts above the limit go to a referral queue.
Every change to a levant fleet deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| fleet ref | str | 12 |
| country code | code | 2 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |

Owner: Underwriting team.
