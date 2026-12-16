# Amer1Hull Insured

Underwriting authority limits apply to the amer1hull insured; amounts above the limit go to a referral queue.
The amer1hull insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| hull ref | str | 16 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| container count | int | 5 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
