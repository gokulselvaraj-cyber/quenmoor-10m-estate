# Levant2Fleet Surveyor

The nightly batch picks up open levant2fleet surveyor records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2fleet surveyor; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| fleet ref | str | 16 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| line count | int | 5 |
| quantity | int | 9 |

Owner: Reinsurance team.
