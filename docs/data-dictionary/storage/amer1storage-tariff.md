# Amer1Storage Tariff

The nightly batch picks up open amer1storage tariff records and carries them into the bordereau extract.
Every change to a amer1storage tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| storage ref | str | 10 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| container count | int | 5 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| country code | code | 2 |
| net amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Finance team.
