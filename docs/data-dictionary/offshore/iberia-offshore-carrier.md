# Iberia Offshore Carrier

The nightly batch picks up open iberia offshore carrier records and carries them into the bordereau extract.
Every change to a iberia offshore carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| offshore ref | str | 16 |
| status code | code | 3 |
| vessel name | str | 40 |
| country code | code | 2 |
| net amount | dec | 15 |
| remarks | str | 120 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| cargo class | code | 4 |

Owner: Operations team.
