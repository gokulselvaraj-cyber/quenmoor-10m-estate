# Amer1Inland Lineslip

The amer1inland lineslip is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer1inland lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| inland ref | str | 12 |
| effective date | date | 8 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| line count | int | 5 |
| status code | code | 3 |
| sum insured | dec | 15 |
| vessel name | str | 40 |

Owner: Reinsurance team.
