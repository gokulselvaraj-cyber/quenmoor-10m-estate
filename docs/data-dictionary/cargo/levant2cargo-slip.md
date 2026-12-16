# Levant2Cargo Slip

The nightly batch picks up open levant2cargo slip records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2cargo slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| cargo ref | str | 12 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| quantity | int | 9 |
| contact email | str | 80 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
