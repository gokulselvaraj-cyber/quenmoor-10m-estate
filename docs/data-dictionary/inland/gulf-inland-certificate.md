# Gulf Inland Certificate

Every change to a gulf inland certificate is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf inland certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| inland ref | str | 16 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| broker ref | str | 14 |
| insured name | str | 60 |
| peril code | code | 4 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| settlement date | date | 8 |
| expiry date | date | 8 |

Owner: Reinsurance team.
