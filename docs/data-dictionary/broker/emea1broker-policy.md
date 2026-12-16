# Emea1Broker Policy

The nightly batch picks up open emea1broker policy records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea1broker policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| broker ref | str | 16 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| remarks | str | 120 |
| settlement date | date | 8 |
| line count | int | 5 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| contact email | str | 80 |

Owner: Underwriting team.
