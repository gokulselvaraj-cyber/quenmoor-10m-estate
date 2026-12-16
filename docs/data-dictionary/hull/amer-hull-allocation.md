# Amer Hull Allocation

Underwriting authority limits apply to the amer hull allocation; amounts above the limit go to a referral queue.
The nightly batch picks up open amer hull allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| hull ref | str | 16 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| effective date | date | 8 |
| container count | int | 5 |
| priority | int | 3 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| quantity | int | 9 |

Owner: Finance team.
