# Emea1Project Endorsement

The emea1project endorsement is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea1project endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| project ref | str | 12 |
| cargo class | code | 4 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| created ts | ts | 26 |

Owner: Reinsurance team.
