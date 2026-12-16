# Emea1Transit Instalment

Every change to a emea1transit instalment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea1transit instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| transit ref | str | 10 |
| country code | code | 2 |
| priority | int | 3 |
| currency code | code | 3 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| contact email | str | 80 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |

Owner: Operations team.
