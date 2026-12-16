# Amer Offshore Settlement

The nightly batch picks up open amer offshore settlement records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer offshore settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| offshore ref | str | 10 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| container count | int | 5 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |

Owner: Finance team.
