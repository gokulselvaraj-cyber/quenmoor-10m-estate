# Apac Transit Reserve

Underwriting authority limits apply to the apac transit reserve; amounts above the limit go to a referral queue.
The apac transit reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| transit ref | str | 16 |
| created by | str | 12 |
| vessel name | str | 40 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
