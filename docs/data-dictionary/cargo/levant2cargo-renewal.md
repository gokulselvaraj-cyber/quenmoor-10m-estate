# Levant2Cargo Renewal

Underwriting authority limits apply to the levant2cargo renewal; amounts above the limit go to a referral queue.
The levant2cargo renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| cargo ref | str | 10 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| created by | str | 12 |

Owner: Reinsurance team.
