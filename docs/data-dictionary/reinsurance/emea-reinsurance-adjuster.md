# Emea Reinsurance Adjuster

Every change to a emea reinsurance adjuster is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea reinsurance adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| reinsurance ref | str | 12 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| priority | int | 3 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |

Owner: Claims team.
