# Emea1Project Premium

Underwriting authority limits apply to the emea1project premium; amounts above the limit go to a referral queue.
The nightly batch picks up open emea1project premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| project ref | str | 10 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
