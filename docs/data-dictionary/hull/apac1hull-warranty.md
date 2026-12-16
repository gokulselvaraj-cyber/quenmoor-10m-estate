# Apac1Hull Warranty

The nightly batch picks up open apac1hull warranty records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac1hull warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| hull ref | str | 12 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |

Owner: Underwriting team.
