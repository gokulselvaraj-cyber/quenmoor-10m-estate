# Levant Cargo Invoice

Underwriting authority limits apply to the levant cargo invoice; amounts above the limit go to a referral queue.
Underwriting authority limits apply to the levant cargo invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| cargo ref | str | 12 |
| lien flag | bool | 1 |
| country code | code | 2 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| contact email | str | 80 |

Owner: Reinsurance team.
