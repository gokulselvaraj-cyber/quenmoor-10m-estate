# Amer Marine Inspection

Underwriting authority limits apply to the amer marine inspection; amounts above the limit go to a referral queue.
The nightly batch picks up open amer marine inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| marine ref | str | 10 |
| peril code | code | 4 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| container count | int | 5 |
| created by | str | 12 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| approved flag | bool | 1 |

Owner: Claims team.
