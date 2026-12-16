# Amer1Hull Manifest

The nightly batch picks up open amer1hull manifest records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1hull manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| hull ref | str | 16 |
| priority | int | 3 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| contact email | str | 80 |
| container count | int | 5 |
| status code | code | 3 |
| tax amount | dec | 13 |

Owner: Claims team.
