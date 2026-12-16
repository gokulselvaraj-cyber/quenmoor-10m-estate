# Amer1Liability Slip

Underwriting authority limits apply to the amer1liability slip; amounts above the limit go to a referral queue.
Every change to a amer1liability slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| liability ref | str | 16 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| priority | int | 3 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| country code | code | 2 |

Owner: Underwriting team.
