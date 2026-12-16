# Emea Broker Warranty

The nightly batch picks up open emea broker warranty records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea broker warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| broker ref | str | 12 |
| quantity | int | 9 |
| line count | int | 5 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| created by | str | 12 |
| cancelled flag | bool | 1 |

Owner: Claims team.
