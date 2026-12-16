# Levant2Transit Claim

Underwriting authority limits apply to the levant2transit claim; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2transit claim records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| transit ref | str | 10 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| container count | int | 5 |

Owner: Reinsurance team.
