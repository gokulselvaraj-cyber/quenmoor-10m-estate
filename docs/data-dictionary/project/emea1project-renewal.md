# Emea1Project Renewal

Underwriting authority limits apply to the emea1project renewal; amounts above the limit go to a referral queue.
The nightly batch picks up open emea1project renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| project ref | str | 16 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |

Owner: Operations team.
