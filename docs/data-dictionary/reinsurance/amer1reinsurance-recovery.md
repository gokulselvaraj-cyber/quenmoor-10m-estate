# Amer1Reinsurance Recovery

The nightly batch picks up open amer1reinsurance recovery records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1reinsurance recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| reinsurance ref | str | 12 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| effective date | date | 8 |
| net amount | dec | 15 |
| insured name | str | 60 |

Owner: Claims team.
