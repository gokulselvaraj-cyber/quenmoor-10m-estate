# Levant Cargo Treaty

Every change to a levant cargo treaty is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant cargo treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| cargo ref | str | 16 |
| country code | code | 2 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| container count | int | 5 |
| created ts | ts | 26 |

Owner: Claims team.
