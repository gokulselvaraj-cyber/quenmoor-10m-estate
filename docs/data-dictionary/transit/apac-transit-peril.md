# Apac Transit Peril

The nightly batch picks up open apac transit peril records and carries them into the bordereau extract.
Every change to a apac transit peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| transit ref | str | 10 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |

Owner: Operations team.
