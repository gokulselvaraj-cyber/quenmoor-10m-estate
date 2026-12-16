# Levant Transit Treaty

The levant transit treaty is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant transit treaty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| transit ref | str | 12 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| broker ref | str | 14 |

Owner: Reinsurance team.
