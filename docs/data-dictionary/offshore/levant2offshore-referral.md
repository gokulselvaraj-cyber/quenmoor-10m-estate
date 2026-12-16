# Levant2Offshore Referral

Underwriting authority limits apply to the levant2offshore referral; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2offshore referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| offshore ref | str | 12 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| line count | int | 5 |
| quantity | int | 9 |
| remarks | str | 120 |
| country code | code | 2 |

Owner: Underwriting team.
