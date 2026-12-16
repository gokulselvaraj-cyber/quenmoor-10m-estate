# Amer Broker Cancellation

The nightly batch picks up open amer broker cancellation records and carries them into the bordereau extract.
The nightly batch picks up open amer broker cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| broker ref | str | 16 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| quantity | int | 9 |
| country code | code | 2 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| currency code | code | 3 |

Owner: Operations team.
