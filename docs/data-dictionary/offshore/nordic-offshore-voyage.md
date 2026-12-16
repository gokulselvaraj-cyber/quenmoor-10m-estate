# Nordic Offshore Voyage

Underwriting authority limits apply to the nordic offshore voyage; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic offshore voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| offshore ref | str | 10 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
