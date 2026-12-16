# Emea Fleet Cession

Underwriting authority limits apply to the emea fleet cession; amounts above the limit go to a referral queue.
Every change to a emea fleet cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| fleet ref | str | 10 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
