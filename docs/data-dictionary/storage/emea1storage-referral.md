# Emea1Storage Referral

Underwriting authority limits apply to the emea1storage referral; amounts above the limit go to a referral queue.
The nightly batch picks up open emea1storage referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| storage ref | str | 10 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| quantity | int | 9 |

Owner: Operations team.
