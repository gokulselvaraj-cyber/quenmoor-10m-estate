# Levant Fleet Allocation

The nightly batch picks up open levant fleet allocation records and carries them into the bordereau extract.
Every change to a levant fleet allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| fleet ref | str | 16 |
| currency code | code | 3 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |

Owner: Claims team.
