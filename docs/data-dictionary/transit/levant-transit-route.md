# Levant Transit Route

The nightly batch picks up open levant transit route records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant transit route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| transit ref | str | 12 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| port of loading | str | 5 |

Owner: Operations team.
