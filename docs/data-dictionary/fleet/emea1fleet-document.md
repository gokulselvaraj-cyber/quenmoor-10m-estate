# Emea1Fleet Document

Every change to a emea1fleet document is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea1fleet document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| fleet ref | str | 12 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| priority | int | 3 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| container count | int | 5 |
| broker ref | str | 14 |

Owner: Claims team.
