# Apac1Transit Audit

Underwriting authority limits apply to the apac1transit audit; amounts above the limit go to a referral queue.
The apac1transit audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| transit ref | str | 12 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| country code | code | 2 |
| lien flag | bool | 1 |
| container count | int | 5 |
| priority | int | 3 |
| created ts | ts | 26 |
| created by | str | 12 |
| cargo class | code | 4 |

Owner: Reinsurance team.
