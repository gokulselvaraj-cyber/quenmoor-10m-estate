# Levant Storage Treaty

Underwriting authority limits apply to the levant storage treaty; amounts above the limit go to a referral queue.
Every change to a levant storage treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| storage ref | str | 10 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Operations team.
