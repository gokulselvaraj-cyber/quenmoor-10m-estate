# Levant Reinsurance Allocation

The levant reinsurance allocation is created when the broker binds cover and is closed once the final settlement is posted.
The levant reinsurance allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| reinsurance ref | str | 16 |
| currency code | code | 3 |
| country code | code | 2 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| contact email | str | 80 |
| broker ref | str | 14 |
| expiry date | date | 8 |

Owner: Claims team.
