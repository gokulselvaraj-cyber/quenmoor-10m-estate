# Emea1Marine Limit

Every change to a emea1marine limit is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea1marine limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| marine ref | str | 12 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| net amount | dec | 15 |

Owner: Finance team.
