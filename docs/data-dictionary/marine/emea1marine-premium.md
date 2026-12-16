# Emea1Marine Premium

Underwriting authority limits apply to the emea1marine premium; amounts above the limit go to a referral queue.
The emea1marine premium is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| marine ref | str | 12 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| reserve amount | dec | 15 |

Owner: Claims team.
