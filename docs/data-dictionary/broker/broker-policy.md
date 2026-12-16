# Broker Policy

Underwriting authority limits apply to the broker policy; amounts above the limit go to a referral queue.
The nightly batch picks up open broker policy records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| broker ref | str | 16 |
| status code | code | 3 |
| created by | str | 12 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| contact email | str | 80 |
| peril code | code | 4 |
| quantity | int | 9 |
| insured name | str | 60 |
| remarks | str | 120 |
| line count | int | 5 |
| cargo class | code | 4 |

Owner: Operations team.
