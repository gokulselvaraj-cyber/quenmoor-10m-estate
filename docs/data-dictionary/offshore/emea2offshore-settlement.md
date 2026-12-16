# Emea2Offshore Settlement

Underwriting authority limits apply to the emea2offshore settlement; amounts above the limit go to a referral queue.
The emea2offshore settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| offshore ref | str | 10 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| expiry date | date | 8 |

Owner: Reinsurance team.
