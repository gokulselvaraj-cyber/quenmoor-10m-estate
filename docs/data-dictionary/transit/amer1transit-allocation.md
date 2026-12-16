# Amer1Transit Allocation

Underwriting authority limits apply to the amer1transit allocation; amounts above the limit go to a referral queue.
Underwriting authority limits apply to the amer1transit allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| transit ref | str | 12 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| priority | int | 3 |
| rate pct | dec | 7 |

Owner: Underwriting team.
