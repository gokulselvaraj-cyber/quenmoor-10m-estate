# Amer1Storage Policy

Underwriting authority limits apply to the amer1storage policy; amounts above the limit go to a referral queue.
The amer1storage policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| storage ref | str | 10 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| line count | int | 5 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| priority | int | 3 |
| contact email | str | 80 |
| vessel name | str | 40 |

Owner: Finance team.
