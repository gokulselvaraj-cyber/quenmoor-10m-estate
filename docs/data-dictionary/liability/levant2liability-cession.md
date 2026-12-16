# Levant2Liability Cession

Every change to a levant2liability cession is written to the audit table with the user id and a timestamp.
Every change to a levant2liability cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| liability ref | str | 10 |
| country code | code | 2 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| currency code | code | 3 |

Owner: Claims team.
