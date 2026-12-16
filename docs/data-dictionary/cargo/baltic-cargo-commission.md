# Baltic Cargo Commission

Underwriting authority limits apply to the baltic cargo commission; amounts above the limit go to a referral queue.
Every change to a baltic cargo commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| cargo ref | str | 12 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| created by | str | 12 |
| cargo class | code | 4 |
| country code | code | 2 |

Owner: Finance team.
