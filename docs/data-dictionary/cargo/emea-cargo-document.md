# Emea Cargo Document

Underwriting authority limits apply to the emea cargo document; amounts above the limit go to a referral queue.
The nightly batch picks up open emea cargo document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| cargo ref | str | 12 |
| contact email | str | 80 |
| net amount | dec | 15 |
| container count | int | 5 |
| sum insured | dec | 15 |
| created by | str | 12 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| expiry date | date | 8 |

Owner: Claims team.
