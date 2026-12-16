# Apac Storage Salvage

The nightly batch picks up open apac storage salvage records and carries them into the bordereau extract.
Every change to a apac storage salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| storage ref | str | 16 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| gross weight kg | dec | 11 |

Owner: Finance team.
