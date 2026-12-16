# Apac Storage Manifest

The nightly batch picks up open apac storage manifest records and carries them into the bordereau extract.
Every change to a apac storage manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| storage ref | str | 10 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| quantity | int | 9 |

Owner: Finance team.
