# Levant Transit Certificate

The nightly batch picks up open levant transit certificate records and carries them into the bordereau extract.
Every change to a levant transit certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| transit ref | str | 12 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| status code | code | 3 |

Owner: Operations team.
