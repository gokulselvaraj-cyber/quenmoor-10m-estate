# Emea2Storage Certificate

The nightly batch picks up open emea2storage certificate records and carries them into the bordereau extract.
Every change to a emea2storage certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| storage ref | str | 12 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| created by | str | 12 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| currency code | code | 3 |

Owner: Finance team.
