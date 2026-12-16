# Apac1Reinsurance Treaty

Every change to a apac1reinsurance treaty is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1reinsurance treaty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| reinsurance ref | str | 16 |
| quantity | int | 9 |
| container count | int | 5 |
| rate pct | dec | 7 |
| country code | code | 2 |
| cargo class | code | 4 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |

Owner: Underwriting team.
