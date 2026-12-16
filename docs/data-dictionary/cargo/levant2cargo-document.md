# Levant2Cargo Document

The nightly batch picks up open levant2cargo document records and carries them into the bordereau extract.
Every change to a levant2cargo document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| cargo ref | str | 16 |
| vessel name | str | 40 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| voyage ref | str | 16 |

Owner: Claims team.
