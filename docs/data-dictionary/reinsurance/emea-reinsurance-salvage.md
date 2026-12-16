# Emea Reinsurance Salvage

Underwriting authority limits apply to the emea reinsurance salvage; amounts above the limit go to a referral queue.
The nightly batch picks up open emea reinsurance salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| reinsurance ref | str | 16 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| status code | code | 3 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| effective date | date | 8 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| cargo class | code | 4 |

Owner: Claims team.
