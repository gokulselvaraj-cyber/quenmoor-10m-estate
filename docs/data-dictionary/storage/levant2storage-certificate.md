# Levant2Storage Certificate

The nightly batch picks up open levant2storage certificate records and carries them into the bordereau extract.
Every change to a levant2storage certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| storage ref | str | 16 |
| settlement date | date | 8 |
| contact email | str | 80 |
| insured name | str | 60 |
| priority | int | 3 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| created by | str | 12 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| effective date | date | 8 |

Owner: Finance team.
