# Levant2Offshore Accumulation

Every change to a levant2offshore accumulation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant2offshore accumulation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| offshore ref | str | 12 |
| port of loading | str | 5 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| country code | code | 2 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
