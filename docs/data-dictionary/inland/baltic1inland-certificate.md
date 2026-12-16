# Baltic1Inland Certificate

The nightly batch picks up open baltic1inland certificate records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic1inland certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| inland ref | str | 10 |
| settlement date | date | 8 |
| line count | int | 5 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| quantity | int | 9 |

Owner: Claims team.
