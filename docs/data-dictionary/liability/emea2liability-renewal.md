# Emea2Liability Renewal

Underwriting authority limits apply to the emea2liability renewal; amounts above the limit go to a referral queue.
The nightly batch picks up open emea2liability renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| liability ref | str | 12 |
| broker ref | str | 14 |
| container count | int | 5 |
| status code | code | 3 |
| line count | int | 5 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |

Owner: Operations team.
