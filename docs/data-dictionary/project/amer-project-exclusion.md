# Amer Project Exclusion

Underwriting authority limits apply to the amer project exclusion; amounts above the limit go to a referral queue.
The nightly batch picks up open amer project exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| project ref | str | 12 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| created by | str | 12 |

Owner: Operations team.
