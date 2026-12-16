# Apac Storage Warranty

Every change to a apac storage warranty is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac storage warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| storage ref | str | 12 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| line count | int | 5 |
| contact email | str | 80 |

Owner: Operations team.
