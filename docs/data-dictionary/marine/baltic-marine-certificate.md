# Baltic Marine Certificate

Underwriting authority limits apply to the baltic marine certificate; amounts above the limit go to a referral queue.
Every change to a baltic marine certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| marine ref | str | 16 |
| voyage ref | str | 16 |
| country code | code | 2 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| treaty ref | str | 12 |
| currency code | code | 3 |

Owner: Claims team.
