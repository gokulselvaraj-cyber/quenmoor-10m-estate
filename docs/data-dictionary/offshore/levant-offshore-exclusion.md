# Levant Offshore Exclusion

Underwriting authority limits apply to the levant offshore exclusion; amounts above the limit go to a referral queue.
The nightly batch picks up open levant offshore exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| offshore ref | str | 10 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| vessel name | str | 40 |

Owner: Operations team.
