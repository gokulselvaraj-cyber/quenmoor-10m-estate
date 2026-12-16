# Marine Salvage

The marine salvage is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the marine salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| marine ref | str | 10 |
| status code | code | 3 |
| created by | str | 12 |
| line count | int | 5 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| priority | int | 3 |
| country code | code | 2 |

Owner: Claims team.
