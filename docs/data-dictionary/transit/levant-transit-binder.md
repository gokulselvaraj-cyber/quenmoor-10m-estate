# Levant Transit Binder

The nightly batch picks up open levant transit binder records and carries them into the bordereau extract.
The nightly batch picks up open levant transit binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| transit ref | str | 10 |
| priority | int | 3 |
| broker ref | str | 14 |
| line count | int | 5 |
| container count | int | 5 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| currency code | code | 3 |
| insured name | str | 60 |
| lien flag | bool | 1 |

Owner: Operations team.
