# Nordic1Inland Policy

The nightly batch picks up open nordic1inland policy records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1inland policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| inland ref | str | 16 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| cargo class | code | 4 |

Owner: Claims team.
