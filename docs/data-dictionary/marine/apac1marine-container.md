# Apac1Marine Container

The nightly batch picks up open apac1marine container records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac1marine container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| marine ref | str | 12 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| status code | code | 3 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| created by | str | 12 |

Owner: Operations team.
