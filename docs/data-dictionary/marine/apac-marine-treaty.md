# Apac Marine Treaty

Underwriting authority limits apply to the apac marine treaty; amounts above the limit go to a referral queue.
The apac marine treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| marine ref | str | 16 |
| country code | code | 2 |
| peril code | code | 4 |
| currency code | code | 3 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| lien flag | bool | 1 |

Owner: Claims team.
