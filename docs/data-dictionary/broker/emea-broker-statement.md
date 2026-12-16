# Emea Broker Statement

The nightly batch picks up open emea broker statement records and carries them into the bordereau extract.
The nightly batch picks up open emea broker statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| broker ref | str | 10 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| container count | int | 5 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Underwriting team.
