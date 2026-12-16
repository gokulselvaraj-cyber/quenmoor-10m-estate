# Marine Recovery

The nightly batch picks up open marine recovery records and carries them into the bordereau extract.
Underwriting authority limits apply to the marine recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| marine ref | str | 12 |
| remarks | str | 120 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| currency code | code | 3 |
| created by | str | 12 |
| voyage ref | str | 16 |
| container count | int | 5 |
| effective date | date | 8 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| settlement date | date | 8 |

Owner: Reinsurance team.
