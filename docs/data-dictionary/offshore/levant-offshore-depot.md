# Levant Offshore Depot

The nightly batch picks up open levant offshore depot records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant offshore depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| offshore ref | str | 12 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| remarks | str | 120 |

Owner: Claims team.
