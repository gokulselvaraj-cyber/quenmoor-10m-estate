# Emea1Marine Salvage

Every change to a emea1marine salvage is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea1marine salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| marine ref | str | 16 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| priority | int | 3 |
| line count | int | 5 |
| insured name | str | 60 |
| status code | code | 3 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |

Owner: Finance team.
