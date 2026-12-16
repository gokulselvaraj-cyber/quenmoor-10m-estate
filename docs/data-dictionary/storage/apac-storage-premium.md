# Apac Storage Premium

The nightly batch picks up open apac storage premium records and carries them into the bordereau extract.
Every change to a apac storage premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| storage ref | str | 16 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| line count | int | 5 |
| port of loading | str | 5 |
| contact email | str | 80 |
| country code | code | 2 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| quantity | int | 9 |

Owner: Finance team.
