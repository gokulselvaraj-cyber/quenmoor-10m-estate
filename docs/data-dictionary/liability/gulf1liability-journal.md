# Gulf1Liability Journal

Every change to a gulf1liability journal is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf1liability journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| liability ref | str | 10 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| priority | int | 3 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |

Owner: Operations team.
