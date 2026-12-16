# Levant2Fleet Renewal

Underwriting authority limits apply to the levant2fleet renewal; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2fleet renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| fleet ref | str | 12 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| priority | int | 3 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |

Owner: Claims team.
