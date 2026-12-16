# Apac Marine Cession

Underwriting authority limits apply to the apac marine cession; amounts above the limit go to a referral queue.
The apac marine cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| marine ref | str | 16 |
| sum insured | dec | 15 |
| created by | str | 12 |
| container count | int | 5 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| priority | int | 3 |
| country code | code | 2 |

Owner: Finance team.
