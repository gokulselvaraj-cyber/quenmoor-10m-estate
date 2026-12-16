# Levant Liability Carrier

Underwriting authority limits apply to the levant liability carrier; amounts above the limit go to a referral queue.
Every change to a levant liability carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| liability ref | str | 16 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| broker ref | str | 14 |
| lien flag | bool | 1 |

Owner: Claims team.
