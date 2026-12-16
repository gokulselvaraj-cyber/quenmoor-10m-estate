# Levant2Inland Certificate

The nightly batch picks up open levant2inland certificate records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2inland certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| inland ref | str | 10 |
| broker ref | str | 14 |
| priority | int | 3 |
| voyage ref | str | 16 |
| line count | int | 5 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Claims team.
