# Emea1Cargo Recovery

Underwriting authority limits apply to the emea1cargo recovery; amounts above the limit go to a referral queue.
The nightly batch picks up open emea1cargo recovery records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| cargo ref | str | 16 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| insured name | str | 60 |
| broker ref | str | 14 |

Owner: Claims team.
