# Emea1Offshore Exposure

Underwriting authority limits apply to the emea1offshore exposure; amounts above the limit go to a referral queue.
The emea1offshore exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| offshore ref | str | 12 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| effective date | date | 8 |
| expiry date | date | 8 |
| insured name | str | 60 |
| approved flag | bool | 1 |

Owner: Underwriting team.
