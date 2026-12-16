# Emea2Cargo Invoice

The nightly batch picks up open emea2cargo invoice records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea2cargo invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| cargo ref | str | 12 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| status code | code | 3 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |

Owner: Operations team.
