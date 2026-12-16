# Apac1Broker Limit

Underwriting authority limits apply to the apac1broker limit; amounts above the limit go to a referral queue.
Underwriting authority limits apply to the apac1broker limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| broker ref | str | 16 |
| created by | str | 12 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| container count | int | 5 |
| reserve amount | dec | 15 |

Owner: Claims team.
